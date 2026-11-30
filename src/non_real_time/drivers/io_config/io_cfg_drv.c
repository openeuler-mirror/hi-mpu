// SPDX-License-Identifier: GPL-2.0-or-later
/*
 * io_config module sdk interface
 *
 * Copyright (c) HiSilicon Technologies Co., Ltd. 2024-2026. All rights reserved.
 */

#include <linux/miscdevice.h>
#include "comm_knl_api.h"
#include "bdinfo.h"
#include "lp_subsys.h"
#include "disp_subsys.h"
#include "io_cfg_api.h"
#include "io_cfg_tbl.h"
#include "io_cfg_hw.h"
#include "io_cfg_drv.h"

static io_cfg_priv_info *g_iocfg_priv = NULL;

static s32 iocfg_set_regs(io_module_cfg_multi_s *cfg)
{
    s32 ret = 0;
    u32 i;

    if (cfg->cnt > MAX_IO_MULTI_REG_CNT) {
        LOG(LOG_ERROR, "Iocfg module(0x%x)'s cnt(0x%x) is invalid!", cfg->module_id, cfg->cnt);
        return -EINVAL;
    }

    for (i = 0; i < cfg->cnt; i++) {
        switch (cfg->type[i]) {
            case IO_MULTI_CFG_REG_TYPE_IOCFG:
                ret = iocfg_reg_read_write(cfg->offset[i], cfg->mask[i], cfg->val[i]);
                break;

            case IO_MULTI_CFG_REG_TYPE_LP:
                ret = lp_subsys_reg_read_write(cfg->offset[i], cfg->mask[i], cfg->val[i]);
                break;

            case IO_MULTI_CFG_REG_TYPE_DISP_SUBSYS:
                ret = disp_subsys_reg_read_write(cfg->offset[i], cfg->mask[i], cfg->val[i]);
                break;

            default:
                LOG(LOG_ERROR, "Iocfg module(0x%x)'s type(0x%x) is invalid!", cfg->module_id, cfg->type[i]);
                return -EINVAL;
        }
    }

    return ret;
}

static s32 iocfg_check_regs_handle(io_module_cfg_multi_s *cfg, u32 *reg_val, u32 cnt)
{
    switch (cfg->type[cnt]) {
        case IO_MULTI_CFG_REG_TYPE_IOCFG:
            iocfg_reg_read(cfg->offset[cnt], reg_val);
            break;

        case IO_MULTI_CFG_REG_TYPE_LP:
            (void)lp_subsys_reg_read(cfg->offset[cnt], reg_val);
            break;

        case IO_MULTI_CFG_REG_TYPE_DISP_SUBSYS:
            (void)disp_subsys_reg_read(cfg->offset[cnt], reg_val);
            break;

        default:
            LOG(LOG_ERROR, "Iocfg module(%u)'s type(%u) is invalid!", cfg->module_id, cfg->type[cnt]);
            return -EINVAL;
    }

    return 0;
}

s32 iocfg_get_regs(io_module_cfg_multi_s *cfg, io_cfg_info_s *info)
{
    u32 reg_val = 0;
    u32 index;
    s32 ret;

    if (cfg->cnt > MAX_IO_MULTI_REG_CNT) {
        LOG(LOG_ERROR, "Iocfg module(0x%x)'s cnt(0x%x) is invalid!", cfg->module_id, cfg->cnt);
        return -EINVAL;
    }

    info->cnt = 0; // 强制初始化info->cnt为0，它是错误计数器

    for (index = 0; index < cfg->cnt; index++) {
        ret = iocfg_check_regs_handle(cfg, &reg_val, index);
        if (ret) {
            LOG(LOG_ERROR, "iocfg check regs failed!");
            return ret;
        }

        reg_val = reg_val & cfg->mask[index];
        if (reg_val != cfg->val[index]) {
            info->type[index] = cfg->type[index];
            info->offset[index] = cfg->offset[index];
            info->mask[index] = cfg->mask[index];
            info->exp_val[index] = cfg->val[index];
            info->real_val[index] = reg_val;
            info->cnt++;
        }
    }

    return 0;
}

static io_module_cfg_multi_s *iocfg_get_module_cfginfo(u32 module_id)
{
    io_module_cfg_multi_s *module_cfg = iocfg_get_cfg_table();
    u32 iocfg_num = iocfg_get_cfg_table_size();
    u32 i;

    if (module_id >= IO_MULTI_CFG_MODULE_MAX) {
        LOG(LOG_ERROR, "iocfg module(%u) is invalid!", module_id);
        return NULL;
    }

    for (i = 0; i < iocfg_num; i++, module_cfg++) {
        if (module_id == module_cfg->module_id) {
            break;
        }
    }

    if (i >= iocfg_num) {
        LOG(LOG_ERROR, "Can't find module(%u)'s ioconfig info!", module_id);
        return NULL;
    }

    if (module_cfg->cnt > MAX_IO_MULTI_REG_CNT) {
        LOG(LOG_ERROR, "module(%u) cnt(%u) is invalid!", module_cfg->module_id, module_cfg->cnt);
        return NULL;
    }

    return module_cfg;
}

s32 iocfg_handle_by_module_id(u32 module_id)
{
    io_module_cfg_multi_s *module_cfg = NULL;
    s32 ret;

    module_cfg = iocfg_get_module_cfginfo(module_id);
    if (!module_cfg) {
        LOG(LOG_ERROR, "module id %u not cfg!", module_id);
        return -EFAULT;
    }

    LOG(LOG_PRINT, "IO config %s module id.", module_cfg->name);

    ret = iocfg_set_regs(module_cfg);
    if (ret) {
        LOG(LOG_ERROR, "set iocfg regs failed!");
    }

    return ret;
}
EXPORT_SYMBOL(iocfg_handle_by_module_id);

static s32 iocfg_get_module_cfg_by_module_id(io_cfg_info_s *info)
{
    io_module_cfg_multi_s *module_cfg = NULL;
    s32 ret;

    module_cfg = iocfg_get_module_cfginfo(info->id);
    if (!module_cfg) {
        LOG(LOG_ERROR, "module id %u not cfg!", info->id);
        return -EFAULT;
    }

    LOG(LOG_PRINT, "IO check %s module id.", module_cfg->name);

    ret = iocfg_get_regs(module_cfg, info);
    if (ret) {
        LOG(LOG_ERROR, "iocfg_get_regs failed!");
    }

    return ret;
}

static s32 iocfg_module_process(u32 index, u32 i)
{
    u32 module_id = index * WORD_BITS_NUM + i;

    if (module_id >= IO_MULTI_CFG_MODULE_MAX) {
        LOG(LOG_WARN, "module_id exceeds IO_MULTI_CFG_MODULE_MAX\n");
        return 0;
    }

    return iocfg_handle_by_module_id(module_id);
}

static s32 iocfg_module_config(void)
{
    u32 index, i;
    s32 ret;

    for (index = 0; index < IO_CONFIG_WORD_NUM; index++) {
        for (i = 0; i < WORD_BITS_NUM; i++) {
            if (!(BIT(i) & g_iocfg_priv->io_cfg_val[index])) {
                continue;
            }

            ret = iocfg_module_process(index, i);
            if (ret != 0) {
                    return ret;
            }
        }
    }

    return 0;
}

static s32 iocfg_dts_prase(struct platform_device *pdev)
{
    struct device_node *np = pdev->dev.of_node;
    struct resource *res = NULL;

    /* 为方便开发期间调试，临时替换基地址映射函数，解除寄存器读写保护 */
    // g_iocfg_priv->regbase = devm_platform_ioremap_resource(pdev, 0);
    // if (!g_iocfg_priv->regbase) {
    //     LOG(LOG_ERROR, "no mem for iocfg%u regbase", 0);
    //     return -ENOMEM;
    // }
    res = platform_get_resource(pdev, IORESOURCE_MEM, 0);
    if (!res) {
        LOG(LOG_ERROR, "get iocfg resource error!");
        return -ENOMEM;
    }

    g_iocfg_priv->regbase = devm_ioremap(&pdev->dev, res->start, resource_size(res));
    if (IS_ERR(g_iocfg_priv->regbase)) {
        return PTR_ERR(g_iocfg_priv->regbase);
    }

    if (of_property_read_u32_array(np, "io_cfg_val", &g_iocfg_priv->io_cfg_val[0],
                                   IO_CONFIG_WORD_NUM)) {
        LOG(LOG_ERROR, "cannot get iocfg value from dtb!");
        return -ENODEV;
    }

    return 0;
}

io_cfg_priv_info *get_iocfg_priv(void)
{
    return g_iocfg_priv;
}

static s32 iocfg_cmd_config_ioctl(unsigned long arg)
{
    u32 module_id;

    if (copy_from_user(&module_id, (void *)(uintptr_t)arg, sizeof(u32))) {
        LOG(LOG_ERROR, "iocfg copy fail");
        return -EFAULT;
    }

    if (module_id >= IO_MULTI_CFG_MODULE_MAX) {
        LOG(LOG_ERROR, "module id(%u) execeed max vale(%u)", module_id, IO_MULTI_CFG_MODULE_MAX);
        return -EINVAL;
    }

    LOG(LOG_PRINT, "io config module id = %u.", module_id);

    return iocfg_handle_by_module_id(module_id);
}

static s32 iocfg_cmd_check_ioctl(unsigned long arg)
{
    io_cfg_info_s info;
    s32 ret;

    if (copy_from_user(&info, (void __user *)(uintptr_t)arg, sizeof(info))) {
        LOG(LOG_ERROR, "copy from user failed");
        return -EFAULT;
    }

    if (info.id >= IO_MULTI_CFG_MODULE_MAX) {
        LOG(LOG_ERROR, "module id(%u) execeed max vale(%u)", info.id, IO_MULTI_CFG_MODULE_MAX);
        return -EINVAL;
    }

    LOG(LOG_PRINT, "io check module id = %u.", info.id);

    ret = iocfg_get_module_cfg_by_module_id(&info);
    if (ret == 0) {
        if (copy_to_user((void __user *)(uintptr_t)arg, &info, sizeof(info))) {
            LOG(LOG_ERROR, "copy to user failed");
            ret = -EFAULT;
        }
    }

    return ret;
}

static long iocfg_ioctl(struct file *pfile, unsigned int cmd, unsigned long arg)
{
    switch (cmd) {
        case IOCFG_CMD_CONFIG:
            return iocfg_cmd_config_ioctl(arg);
        case IOCFG_CMD_CHECK:
            return iocfg_cmd_check_ioctl(arg);
        case IOCFG_CMD_RESET:
            return iocfg_module_config();
        default:
            LOG(LOG_ERROR, "cmd(%u) invalid", _IOC_NR(cmd));
            return -EINVAL;
    }

    return 0;
}

static s32 iocfg_get_reg_val(io_module_cfg_multi_s *cfg, u32 cnt, char *arr, u32 len)
{
    u32 reg_val = 0;
    s32 ret;

    ret = iocfg_check_regs_handle(cfg, &reg_val, cnt);
    if (ret) {
        LOG(LOG_ERROR, "iocfg get regs value failed!");
        return ret;
    }

    ret = sprintf_s(arr, len, "0x%x ", reg_val);
    if (ret < 0) {
        LOG(LOG_ERROR, "sprintf_s failed!");
        return ret;
    }

    return 0;
}

static s32 iocfg_get_cfg_regs(char *str, u32 str_len, io_module_cfg_multi_s *cfg)
{
    char arr[IO_CFG_STR_MAX_SIZE] = {0};
    u32 index;
    s32 ret;

    for (index = 0; index < cfg->cnt; index++) {
        ret = iocfg_get_reg_val(cfg, index, arr, IO_CFG_STR_MAX_SIZE);
        if (ret) {
            LOG(LOG_ERROR, "iocfg_get_reg_val failed! ret = %d", ret);
            return ret;
        }

        ret = strcat_s(str, str_len - (strlen(str) + 1), arr);
        if (ret) {
            LOG(LOG_ERROR, "strcat_s failed!");
            return ret;
        }
    }

    ret = strcat_s(str, str_len - (strlen(str) + IO_CFG_EOT_CHARACTER + 1), "}\n");
    if (ret) {
        LOG(LOG_ERROR, "strcat_s failed!");
    }

    return ret;
}

static ssize_t iocfg_show(struct kobject *kobj, struct kobj_attribute *attr, char *buf)
{
    io_module_cfg_multi_s *module_cfg = NULL;
    char str[IO_CFG_BUF_SIZE] = {0};
    u32 module_id, index, bit_num;
    char *pos = buf;
    s32 ret;

    for (index = 0; index < IO_CONFIG_WORD_NUM; index++) {
        for (bit_num = 0; bit_num < WORD_BITS_NUM; bit_num++) {
            if (!(BIT(bit_num) & g_iocfg_priv->io_cfg_val[index])) {
                continue;
            }

            module_id = index * WORD_BITS_NUM + bit_num;
            module_cfg = iocfg_get_module_cfginfo(module_id);
            if (!module_cfg) {
                LOG(LOG_ERROR, "module id %u not cfg!", module_id);
                return -EFAULT;
            }

            ret = sprintf_s(str, sizeof(str), "ID-%u: reg_cnt[%u] = { ", module_id, module_cfg->cnt);
            if (ret < 0) {
                LOG(LOG_ERROR, "sprintf_s failed!");
                return -EFAULT;
            }
            ret = iocfg_get_cfg_regs(str, IO_CFG_BUF_SIZE, module_cfg);
            if (ret) {
                return -EFAULT;
            }

            /* 内核接口定义PAGE_SIZE为buf的size */
            ret = strcpy_s(pos, PAGE_SIZE - (pos - buf), str);
            if (ret) {
                LOG(LOG_ERROR, "strcpy_s failed!");
                return -EFAULT;
            }
            pos += strlen(str);
        }
    }

    return strlen(buf);
}

static ssize_t iocfg_store(struct kobject *kobj, struct kobj_attribute *attr, const char *buf, size_t len)
{
    u32 iocfg_val[IO_CONFIG_WORD_NUM] = {0};
    ssize_t ret = (ssize_t)len;
    char *next_token = NULL;
    char *pval = NULL;
    char *tmp = NULL;
    u32 cnt = 0;

    LOG(LOG_PRINT, "buf_len : %lu, buf : %s", len, buf);
    if (len >= IO_CONFIG_WORD_NUM * IO_CFG_STR_MAX_SIZE) {
        LOG(LOG_ERROR, "input len is overload");
        return -EINVAL;
    }

    tmp = kzalloc(len + 1, GFP_KERNEL);
    if (!tmp) {
        LOG(LOG_ERROR, "alloc memory failed!");
        return -ENOMEM;
    }
    (void)memcpy_s(tmp, len, buf, len);

    pval = strtok_s(tmp, "/", &next_token);
    while (pval) {
        if (cnt >= IO_CONFIG_WORD_NUM) {
            LOG(LOG_ERROR, "cnt(%u) is invalid!", cnt);
            ret = -EINVAL;
            goto exit;
        }

        if (sscanf_s(pval, "%x", &iocfg_val[cnt]) <= 0) {
            LOG(LOG_ERROR, "sscanf_s failed!");
            ret = -EFAULT;
            goto exit;
        }
        cnt++;
        pval = strtok_s(NULL, "/", &next_token);
    };

    if (memcpy_s(g_iocfg_priv->io_cfg_val, sizeof(g_iocfg_priv->io_cfg_val), iocfg_val, sizeof(iocfg_val))) {
        ret = -EFAULT;
        goto exit;
    }

    if (iocfg_module_config()) {
        LOG(LOG_ERROR, "iocfg module config failed!");
        ret = -EFAULT;
    }

exit:
    kfree(tmp);

    return ret;
}

static ssize_t iodrv_store(struct kobject *kobj, struct kobj_attribute *attr, const char *buf, size_t len)
{
    char input_str[IO_CFG_DRV_WORD_MAX_LEN] = {0};
    ssize_t ret_len = (ssize_t)len;
    u32 pin_id, drv_val;
    s32 ret;

    LOG(LOG_PRINT, "buf_len:%lu, buf:%s", len, buf);
    if (len > IO_CFG_DRV_WORD_MAX_LEN) {
        LOG(LOG_ERROR, "input len is overload");
        return -EINVAL;
    }

    ret = memcpy_s(input_str, IO_CFG_DRV_WORD_MAX_LEN, buf, len);
    if (ret) {
        LOG(LOG_ERROR, "memcpy input str failed(ret=%d)", ret);
        return -EINVAL;
    }

    if (sscanf_s(input_str, "%u-%u", &pin_id, &drv_val) != 0x2) {
        LOG(LOG_ERROR, "invalid input format, str: %s", input_str);
        return -EINVAL;
    }

    ret = iocfg_drv_write(pin_id, drv_val);
    if (ret) {
        LOG(LOG_ERROR, "iocfg drv write failed, pin_id:%u, drv_val:%u(ret=%d)", pin_id, drv_val, ret);
        return -EINVAL;
    }

    return ret_len;
}

static ssize_t iodrv_show(struct kobject *kobj, struct kobj_attribute *attr, char *buf)
{
    char all_drv_info[IO_CFG_DRV_BUF_SIZE] = {0};
    const char show_header[] = "pin-value\n";
    s32 ret;

    ret = strncat_s(all_drv_info, IO_CFG_DRV_BUF_SIZE, show_header, strlen(show_header));
    if (ret) {
        LOG(LOG_ERROR, "init iocfg drv cfg failed(ret=%d).", ret);
        return -EFAULT;
    }

    ret = iocfg_drv_read_all(all_drv_info, IO_CFG_DRV_BUF_SIZE);
    if (ret) {
        LOG(LOG_ERROR, "iocfg drv read all failed(ret=%d).", ret);
        return -EFAULT;
    }

    ret = memcpy_s(buf, PAGE_SIZE, all_drv_info, IO_CFG_DRV_BUF_SIZE);
    if (ret) {
        LOG(LOG_ERROR, "memcpy drv cfg info failed(ret=%d).", ret);
        return -EINVAL;
    }

    return strlen(buf);
}

const struct file_operations g_iocfg_fops = {
    .owner = THIS_MODULE,
    .unlocked_ioctl = iocfg_ioctl,
};

static struct kobj_attribute iocfg_sysfs_attr = __ATTR(iocfg_sysfs, 0644, iocfg_show, iocfg_store);
static struct kobj_attribute iocfg_drvfs_attr = __ATTR(iocfg_drvfs, 0644, iodrv_show, iodrv_store);
static const struct attribute *iocfg_sysfs_attrs[] = {
    &iocfg_sysfs_attr.attr,
    &iocfg_drvfs_attr.attr,
    NULL,
};

static int iocfg_probe(struct platform_device *pdev)
{
    struct kobject *iocfg_kobj = NULL;
    s32 ret;

    if (lp_subsys_ready() == 0) {
        LOG(LOG_ERROR, "lp subsys not ready!");
        return -EFAULT;
    }

    g_iocfg_priv = devm_kzalloc(&pdev->dev, sizeof(*g_iocfg_priv), GFP_KERNEL);
    if (!g_iocfg_priv) {
        LOG(LOG_ERROR, "kzalloc io cfg priv mem failed");
        return -ENOMEM;
    }

    ret = iocfg_dts_prase(pdev);
    if (ret) {
        LOG(LOG_ERROR, "io_cfg dts prase failed(%d)!", ret);
        return ret;
    }

    ret = iocfg_module_config();
    if (ret) {
        return ret;
    }

    g_iocfg_priv->pdev = pdev;
    g_iocfg_priv->miscdev.minor = MISC_DYNAMIC_MINOR;
    g_iocfg_priv->miscdev.name = IO_CONFIG_NAME;
    g_iocfg_priv->miscdev.fops = &g_iocfg_fops;
    g_iocfg_priv->miscdev.parent = &pdev->dev;
    ret = misc_register(&g_iocfg_priv->miscdev);
    if (ret) {
        LOG(LOG_ERROR, "misc register failed");
        return ret;
    }

    iocfg_kobj = kobject_create_and_add("ioconfig", NULL);
    if (!iocfg_kobj) {
        LOG(LOG_ERROR, "kobject create and add failed");
        misc_deregister(&g_iocfg_priv->miscdev);
        return -ENOMEM;
    }

    ret = sysfs_create_files(iocfg_kobj, iocfg_sysfs_attrs);
    if (ret) {
        LOG(LOG_ERROR, "sysfs create files failed");
        misc_deregister(&g_iocfg_priv->miscdev);
        kobject_put(iocfg_kobj);
        return ret;
    }
    g_iocfg_priv->kobj = iocfg_kobj;

    LOG(LOG_PRINT, "IO CONFIG probe success.");

    return ret;
}

static int iocfg_remove(struct platform_device *pdev)
{
    if (!g_iocfg_priv) {
        return 0;
    }

    if (g_iocfg_priv->kobj) {
        sysfs_remove_files(g_iocfg_priv->kobj, iocfg_sysfs_attrs);
        kobject_put(g_iocfg_priv->kobj);
    }

    misc_deregister(&g_iocfg_priv->miscdev);

    g_iocfg_priv = NULL;

    return 0;
}

static const struct of_device_id g_iocfg_match[] = {
    { .compatible = "hisilicon, hisi_iocfg" }, {}
};

static struct platform_driver g_iocfg_driver = {
    .probe = iocfg_probe,
    .remove = iocfg_remove,
    .driver = {
        .name = "iocfg_dev",
        .of_match_table = g_iocfg_match,
    },
};

module_platform_driver(g_iocfg_driver);

MODULE_AUTHOR("HiSilicon Technologies Co., Ltd");
MODULE_LICENSE("GPL v2");
MODULE_DESCRIPTION("io_config driver");
