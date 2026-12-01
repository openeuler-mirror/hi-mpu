// SPDX-License-Identifier: GPL-2.0-or-later
/*
 * Description: efuse driver data structure and API files
 *
 * Copyright (c) HiSilicon Technologies Co., Ltd. 2024-2026. All rights reserved.
 */

#include <asm/io.h>
#include <asm/uaccess.h>
#include <linux/module.h>
#include <linux/slab.h>
#include <linux/init.h>
#include <linux/platform_device.h>
#include <linux/io.h>
#include <linux/mutex.h>
#include <linux/types.h>
#include <linux/errno.h>
#include <linux/delay.h>

#include "comm_knl_api.h"
#include "msg_mailbox.h"
#include "efuse.h"

#define EFUSE_MODULE_NAME     "[efuse]:"

typedef struct _efuse_device {
    cdev_st cdev;
    struct mutex lock;
} efuse_dev_t;

static efuse_dev_t g_efuse_dev;

/* ---------------Efuse Domain Check APIs--------- */
static s32 validate_input_field(u32 data, u32 bit_width)
{
    u32 max_value;

    /* 1 word include 32bit, so bit_width must between 0 and 32 */
    if (bit_width > 32) {
        LOG(LOG_ERROR, EFUSE_MODULE_NAME"bit width(%u) is invalid\n", bit_width);
        return -EINVAL;
    }

    max_value = (1UL << bit_width) - 1;

    if (data > max_value || data == 0) {
        LOG(LOG_ERROR, EFUSE_MODULE_NAME"field value(%u) is invalid\n", data);
        return -EINVAL;
    }

    return 0;
}

static s32 get_wr_data(u32 *wr_data, u8 *buf, s32 usr_space)
{
    u32 ret;

    if (usr_space) {
        ret = copy_from_user(wr_data, buf, sizeof(u32));
        if (ret) {
            return -EFAULT;
        }
    } else {
        *wr_data = *(u32 *)buf;
    }

    return 0;
}

/* ---------------Efuse Domain APIs--------------- */
static s32 efuse_field_chk(u8 *buf, struct efuse_field_s *field, s32 usr_space, u32 bit_cnt)
{
    u32 wr_data = 0;
    s32 ret;

    ret = get_wr_data(&wr_data, buf, usr_space);
    if (ret) {
        return ret;
    }

    return validate_input_field(wr_data, bit_cnt);
}

static s32 efuse_single_bit_chk(u8 *buf, struct efuse_field_s *field, s32 usr_space)
{
    u32 wr_data = 0;
    s32 ret;

    ret = get_wr_data(&wr_data, buf, usr_space);
    if (ret) {
        return ret;
    }

    if (wr_data != 1) {
        /*
         * 1. Writing 0 has no meaning
         * 2. if wr_data != 1, then the value cannot be trusted
         */
        LOG(LOG_ERROR, EFUSE_MODULE_NAME"write value(%u) is invalid\n", wr_data);
        return -EINVAL;
    }

    return 0;
}

static s32 efuse_domain_chk(u8 *buf, struct efuse_field_s *field, s32 usr_space)
{
    s32 first_set_bit;
    s32 last_set_bit;
    s32 width = 0;
    s32 ret;

    if (field->word_mask == 0) {
        LOG(LOG_ERROR, EFUSE_MODULE_NAME "[%u] word mask is invalid, please correct it!", field->id);
        return -EINVAL;
    }

    last_set_bit = fls(field->word_mask); /* 最左边的bit */
    first_set_bit = ffs(field->word_mask); /* 最右边的bit */
    width = last_set_bit - first_set_bit + 1;

    if (width == 1) {
        ret = efuse_single_bit_chk(buf, field, usr_space);
    } else {
        ret = efuse_field_chk(buf, field, usr_space, width);
    }

    if (ret) {
        LOG(LOG_ERROR, EFUSE_MODULE_NAME "[%u] check invalid, please correct it!", field->id);
    }

    return ret;
}

static void dump_buf_u32(u32 *buf, u32 len, u32 size)
{
    u32 i;

    if (len * sizeof(u32) > size) {
        len = size / sizeof(u32);
    }

    for (i = 0; i < len; i++) {
        printk("%08x ", buf[i]);
        if ((i + 1) % 4 == 0) { /* every line print 4 words */
            printk("\n");
        }
    }
    printk("\n");
}

static s32 parse_single_word_data(u32 num, u32 mask)
{
    s32 shift;

    shift = ffs(mask) - 1;
    if (shift >= 0) {
        return ((num << shift) & mask);
    } else {
        return 0;
    }
}

static s32 recovery_single_word_data(u32 num, u32 mask)
{
    s32 shift;

    shift = ffs(mask) - 1;
    if (shift >= 0) {
        return (num >> shift);
    } else {
        return num;
    }
}

static void efuse_dump_failed_domain(u32 *ori_buf, u32 fail_id, u32 domain_cnt, u32 len, u32 max_size)
{
    struct efuse_field_s *field;
    u32 *ori_buf_ptr = ori_buf;
    u32 field_word_cnt;
    u32 field_id;
    u32 i;

    if (len > max_size) {
        len = max_size;
    }

    for (i = 0; i < domain_cnt; i++) {
        field_id = *ori_buf_ptr;
        field = efuse_map_get_field_by_id(field_id);
        if (field == NULL) {
            LOG(LOG_ERROR, EFUSE_MODULE_NAME "err: invalid field id %u\n", field_id);
            return;
        }

        ori_buf_ptr += 2;  /* 跳过 field_id 和 word_offset, 共2个字 */
        field_word_cnt = *ori_buf_ptr;
        ori_buf_ptr++;
        if (((ori_buf_ptr - ori_buf) + field_word_cnt) * sizeof(u32) > len) {
            LOG(LOG_ERROR, EFUSE_MODULE_NAME "invalid value:field_word_cnt(%u),len(%u)", field_word_cnt, len);
            return;
        }

        if (field_id == fail_id) {
            LOG(LOG_ERROR, EFUSE_MODULE_NAME "field_id(%u) is equal to fail_id(%u)", field_id, fail_id);
            dump_buf_u32(ori_buf_ptr, field_word_cnt, sizeof(u32) * field_word_cnt);
            return;
        }
        /* Move to next efuse filed */
        ori_buf_ptr += field_word_cnt;
    }

    return;
}

static s32 efuse_convert_wr_buf(sec_efuse_write_req_s* write_req, u32 domain_cnt, u32 write_word_cnt)
{
    u32 *efuse_wr_buf = write_req->buf;
    struct efuse_field_s *field = NULL;
    u32 field_word_cnt;
    u32 word_data;
    u32 field_id;
    u32 i;
    u32 check_word_cnt = 0;

    for (i = 0; i < domain_cnt; i++) {
        if (check_word_cnt + FIELD_BUF_DATA_OFFSET > write_word_cnt) {
            LOG(LOG_ERROR, EFUSE_MODULE_NAME"current cnt(%u:%u) exceeds total cnt(%u)\n",
                check_word_cnt, FIELD_BUF_DATA_OFFSET, write_word_cnt);
            return -EINVAL;
        }
        field_id = *efuse_wr_buf;
        field = efuse_map_get_field_by_id(field_id);
        if (field == NULL) {
            LOG(LOG_ERROR, EFUSE_MODULE_NAME "err: field_id=0x%x", field_id);
            return -EINVAL;
        }

        efuse_wr_buf++;
        /* 设置为word_offset */
        *efuse_wr_buf = field->word_offset;
        efuse_wr_buf++;

        field_word_cnt = *efuse_wr_buf;
        if (field_word_cnt != field->word_len) {
            LOG(LOG_ERROR, EFUSE_MODULE_NAME "err: field_word_cnt=%u, field->word_len=%u",
                field_word_cnt, field->word_len);
            return -EINVAL;
        }
        check_word_cnt += FIELD_BUF_DATA_OFFSET;
        if (check_word_cnt + field_word_cnt > write_word_cnt) {
            LOG(LOG_ERROR, EFUSE_MODULE_NAME"current cnt(%u:%u) exceeds total cnt(%u)\n",
                check_word_cnt, field_word_cnt, write_word_cnt);
            return -EINVAL;
        }
        efuse_wr_buf++;
        word_data = *efuse_wr_buf;

        /* 如果是只有一个u32, 那么调整到mask表示的bit段去; 如果是更长的, 则保持数据部分不变 */
        if (field_word_cnt == 1) {
            *efuse_wr_buf = parse_single_word_data(word_data, field->word_mask);
        }
        check_word_cnt += field_word_cnt;
        /* Move to next efuse filed */
        efuse_wr_buf += field_word_cnt;
    }

    write_req->field_num = domain_cnt;

    return 0;
}

static s32 efuse_domains_req_para_check(efuse_req_t *req)
{
    if (req == NULL) {
        LOG(LOG_ERROR, EFUSE_MODULE_NAME "invalid req");
        return -EINVAL;
    }

    if (req->request.req.data == NULL) {
        LOG(LOG_ERROR, EFUSE_MODULE_NAME "invalid req data");
        return -EINVAL;
    }

    if (req->request.req.len * sizeof(u8) > EFUSE_DATA_BUF_SIZE * sizeof(u32)) {
        LOG(LOG_ERROR, EFUSE_MODULE_NAME "invalid req_len(%u)", req->request.req.len);
        return -EINVAL;
    }

    if (req->request.req.domain >= EFUSE_DOMAIN_MAX) {
        LOG(LOG_ERROR, EFUSE_MODULE_NAME "invalid domain_cnt(%u)", req->request.req.domain);
        return -EINVAL;
    }

    return 0;
}

static s32 efuse_msg_write_handle(efuse_req_t *req, sec_efuse_write_req_s *write_req, u32 *ori_buf,
                                  u32 *resp_buf, u32 size_max)
{
    u32 domain_cnt = req->request.req.domain;
    sec_efuse_write_resp_s *resp;
    u32 rcv_len;
    s32 ret = 0;

    write_req->hd.cmd = 0x3;
    write_req->hd.sub_cmd = 0x0;
    write_req->need_check = 1;

    ret = msg_send_to_security_fw(write_req, sizeof(sec_efuse_write_req_s) - sizeof(u16), resp_buf, size_max, &rcv_len);
    if (ret || rcv_len > size_max) {
        LOG(LOG_ERROR, EFUSE_MODULE_NAME "msg send to security fw failed:ret(%d), rcv_len(%u)",
            ret, rcv_len);
        return ret;
    }

    resp = (sec_efuse_write_resp_s *)(uintptr_t)resp_buf;
    if (resp->rsp_code == 0) {
        return 0;
    }

    if (resp->rsp_code == SEC_EFUSE_WRITE_BURN_ERR) {
        LOG(LOG_ERROR, "efuse write failed!! rsp_code=0x%x fail_id(0x%x)", resp->rsp_code, resp->fail_id);
    } else {
        LOG(LOG_ERROR, "efuse check failed!! no one field were write done!! rsp_code(0x%x) fail_id(0x%x)",
            resp->rsp_code, resp->fail_id);
    }

    if (resp->fail_id <= EFUSE_DOMAIN_MAX) {
        efuse_dump_failed_domain(ori_buf, resp->fail_id, domain_cnt, req->request.req.len * sizeof(u8),
                                 size_max);
    }

    return -EFAULT;
}

static s32 efuse_alloc_buffer(u32 **resp_buf, u32 **ori_buf, sec_efuse_write_req_s **write_req)
{
    u32 buf_size_max = sizeof(u32) * MAILBOX_MAX_RSP_DATA_NUM;
    s32 ret = -ENOMEM;

    *resp_buf = kzalloc(buf_size_max, GFP_KERNEL);
    if (*resp_buf == NULL) {
        LOG(LOG_ERROR, EFUSE_MODULE_NAME "kzalloc resp_buf failed!");
        return ret;
    }

    *ori_buf = kzalloc(buf_size_max, GFP_KERNEL);
    if (*ori_buf == NULL) {
        LOG(LOG_ERROR, EFUSE_MODULE_NAME "kzalloc ori_buf failed!");
        goto err_alloc_buf;
    }

    *write_req = kzalloc(sizeof(sec_efuse_write_req_s), GFP_KERNEL);
    if (*write_req == NULL) {
        LOG(LOG_ERROR, EFUSE_MODULE_NAME "kzalloc write_req failed!");
        goto err_alloc_write_req;
    }
    return 0;

err_alloc_write_req:
    kfree(*ori_buf);
err_alloc_buf:
    kfree(*resp_buf);
    return ret;
}

/* ---------------Driver APIs--------------- */
static s32 efuse_multi_domain_request(efuse_req_t *req)
{
    u32 buf_size_max = sizeof(u32) * MAILBOX_MAX_RSP_DATA_NUM;
    u32 domain_cnt = req->request.req.domain;
    sec_efuse_write_req_s *write_req = NULL;
    u32 *resp_buf = NULL;
    u32 *ori_buf = NULL;
    s32 ret = -ENOMEM;
    u32 write_word_cnt = 0;

    if (req->rw != EFUSE_WR_REQ) {
        LOG(LOG_ERROR, "Multi domain request only supports writing operation");
        return -EINVAL;
    }

    ret = efuse_alloc_buffer(&resp_buf, &ori_buf, &write_req);
    if (ret) {
        return ret;
    }

    if (req->request.req.len > buf_size_max) {
        ret = -EINVAL;
        LOG(LOG_ERROR, EFUSE_MODULE_NAME "Buffer size exceeded!");
        goto err_exit;
    }

    if (copy_from_user((u8 *)write_req->buf, req->request.req.data, req->request.req.len * sizeof(u8))) {
        ret = -EAGAIN;
        LOG(LOG_ERROR, EFUSE_MODULE_NAME "copy_from_user failed!");
        goto err_exit;
    }

    ret = memcpy_s(ori_buf, buf_size_max, write_req->buf, req->request.req.len * sizeof(u8));
    if (ret) {
        ret = -EFAULT;
        LOG(LOG_ERROR, EFUSE_MODULE_NAME "memcpy_s ori_buf failed!");
        goto err_exit;
    }
    write_word_cnt = (req->request.req.len + sizeof(u32) - 1) / sizeof(u32);
    ret = efuse_convert_wr_buf(write_req, domain_cnt, write_word_cnt);
    if (ret) {
        goto err_exit;
    }

    ret = efuse_msg_write_handle(req, write_req, ori_buf, resp_buf, buf_size_max);

err_exit:
    kfree(write_req);
    kfree(ori_buf);
    kfree(resp_buf);

    return ret;
}

static s32 efuse_prepare_buffer(u32 **resp_buf, u32 **send_buf, u32 **data_buf,
    sec_efuse_write_req_s **write_req, u8 __user *buf, struct efuse_field_s *field)
{
    s32 ret = -ENOMEM;
    u32 buf_size_max = sizeof(u32) * MAILBOX_MAX_RSP_DATA_NUM;

    *resp_buf = kzalloc(buf_size_max, GFP_KERNEL);
    if (*resp_buf == NULL) {
        LOG(LOG_ERROR, EFUSE_MODULE_NAME "kzalloc resp_buf failed!");
        return ret;
    }

    *send_buf = kzalloc(buf_size_max, GFP_KERNEL);
    if (*send_buf == NULL) {
        LOG(LOG_ERROR, EFUSE_MODULE_NAME "kzalloc send_buf failed!");
        goto err_alloc_buf;
    }

    *write_req = kzalloc(sizeof(sec_efuse_write_req_s), GFP_KERNEL);
    if (*write_req == NULL) {
        LOG(LOG_ERROR, EFUSE_MODULE_NAME "kzalloc write_req failed!");
        goto err_alloc_write_req;
    }
    (*send_buf)[0] = field->id;
    (*send_buf)[1] = field->word_offset;
    (*send_buf)[2] = field->word_len;

    *data_buf = *send_buf;
    *data_buf += FIELD_BUF_DATA_OFFSET;

    if (copy_from_user(*data_buf, (u32 __user *)buf, field->word_len * sizeof(u32))) {
        ret = -EAGAIN;
        LOG(LOG_ERROR, EFUSE_MODULE_NAME "copy_from_user failed!");
        goto err_exit;
    }
    return 0;
err_exit:
    kfree(*write_req);
err_alloc_write_req:
    kfree(*send_buf);
err_alloc_buf:
    kfree(*resp_buf);
    return ret;
}

static void efuse_free_buffer(u32 *resp_buf, u32 *send_buf, sec_efuse_write_req_s *write_req)
{
    kfree(write_req);
    kfree(send_buf);
    kfree(resp_buf);
    return;
}

static s32 efuse_rw_field_by_hiss(efuse_req_t *req, s32 rw, u8 __user *buf, struct efuse_field_s *field)
{
    u32 buf_size_max = sizeof(u32) * MAILBOX_MAX_RSP_DATA_NUM;
    sec_efuse_write_req_s *write_req = NULL;
    u32 *resp_buf = NULL;
    u32 *send_buf = NULL;
    u32* data_buf = NULL;
    s32 ret = -ENOMEM;
    u32 write_word_cnt = 0;

    ret = efuse_prepare_buffer(&resp_buf, &send_buf, &data_buf, &write_req, buf, field);
    if (ret) {
        return ret;
    }

    ret = memcpy_s(write_req->buf, sizeof(u32) * EFUSE_DATA_BUF_SIZE, send_buf,
                   (field->word_len + FIELD_BUF_DATA_OFFSET) * sizeof(u32));
    if (ret) {
        LOG(LOG_ERROR, EFUSE_MODULE_NAME "memcpy_s failed!");
        goto err_exit;
    }

    if (rw == EFUSE_RD_REQ) {
        write_req->operation = 1; /* 读 */
    } else {
        ret = efuse_domain_chk((u8 *)data_buf, field, 1);
        if (ret) {
            LOG(LOG_ERROR, EFUSE_MODULE_NAME"domain field check failed\n");
            goto err_exit;
        }
    }
    write_word_cnt = field->word_len + FIELD_BUF_DATA_OFFSET;
    ret = efuse_convert_wr_buf(write_req, 1, write_word_cnt);
    if (ret) {
        goto err_exit;
    }

    req->request.req.domain = 1;
    ret = efuse_msg_write_handle(req, write_req, send_buf, resp_buf, buf_size_max);
    if (ret) {
        goto err_exit;
    }

    if (rw == EFUSE_RD_REQ) {
        data_buf = resp_buf;
        data_buf += (FIELD_BUF_DATA_OFFSET + DATA_BUF_U32_OFFSET);
        *data_buf = recovery_single_word_data(*data_buf, field->word_mask);
        if (copy_to_user((u32 __user *)buf, data_buf, field->word_len * sizeof(u32))) {
            ret = -EFAULT;
            LOG(LOG_ERROR, EFUSE_MODULE_NAME"copy_to_user failed\n");
        }
    }

err_exit:
    efuse_free_buffer(resp_buf, send_buf, write_req);
    return ret;
}

static u32 is_proc_len_invalid(u32 proc_len, struct wr_buf_check_request *chk_req)
{
    if (proc_len > chk_req->len) {
        chk_req->result = WR_BUF_FILED_OUT_OF_RANGE;
        LOG(LOG_ERROR, EFUSE_MODULE_NAME "proc_len(%u) exceeds check len(%u)!", proc_len, chk_req->len);
        return -EINVAL;
    }

    return 0;
}

static bool is_field_id_valid(struct wr_buf_check_request *chk_req, u32 field_id, struct efuse_field_s **field)
{
    if (field_id >= EFUSE_DOMAIN_MAX) {
        chk_req->result = WR_BUF_FIELD_CNT_ERROR;
        LOG(LOG_ERROR, EFUSE_MODULE_NAME "field_id(%u) max domain id(%u)!", field_id, EFUSE_DOMAIN_MAX);
        return false;
    }

    *field = efuse_map_get_field_by_id(field_id);
    if (*field == NULL) {
        chk_req->result = WR_BUF_FIELD_ID_NONENTRY;
        return false;
    }

    return true;
}

static bool is_field_length_valid(struct wr_buf_check_request *chk_req, u8 **efuse_wr_buf,
                                  u32 *proc_len, struct efuse_field_s *field, u32 field_word_cnt)
{
    if (field_word_cnt != field->word_len) {
        chk_req->result = WR_BUF_FIELD_CNT_NOMATCH;
        LOG(LOG_ERROR, EFUSE_MODULE_NAME "field word cnt(%u) dosen't match word len(%u)!",
            field_word_cnt, field->word_len);
        return false;
    }

    *proc_len += sizeof(u32) * field_word_cnt;
    if (is_proc_len_invalid(*proc_len, chk_req)) {
        return false;
    }

    *efuse_wr_buf += sizeof(field_word_cnt);
    return true;
}

static s32 efuse_wr_buf_check_fileds(struct wr_buf_check_request *chk_req,
                                     u32 domain_cnt, u8 *efuse_wr_buf,
                                     u32 proc_len)
{
    struct efuse_field_s *field = NULL;
    u32 proc_field_cnt = 0;
    u32 field_word_cnt;
    u32 field_id;
    u32 i;

    for (i = 0; i < domain_cnt; i++) {
        chk_req->err_id = i;
        proc_len += sizeof(u32) * FIELD_BUF_DATA_OFFSET;
        if (is_proc_len_invalid(proc_len, chk_req)) {
            return -EINVAL;
        }

        field_id = *(u32 *)efuse_wr_buf;
        if (!is_field_id_valid(chk_req, field_id, &field)) {
            return -EINVAL;
        }

        efuse_wr_buf += sizeof(field_id) + sizeof(field->word_offset);
        field_word_cnt = *(u32 *)efuse_wr_buf;
        if (!is_field_length_valid(chk_req, &efuse_wr_buf, &proc_len, field, field_word_cnt)) {
            return -EINVAL;
        }

        if (efuse_domain_chk(efuse_wr_buf, field, 0)) {
            chk_req->result = WR_BUF_FIELD_VALUE_ERROR;
            return -EINVAL;
        }

        /* Move to next efuse filed */
        efuse_wr_buf += sizeof(u32) * field_word_cnt;
        proc_field_cnt++;
    }

    if (proc_len != chk_req->len) {
        chk_req->result = WR_BUF_LEN_TRUNCATED;
        return -EINVAL;
    }

    if (proc_field_cnt != domain_cnt) {
        chk_req->result = WR_BUF_FIELD_CNT_NOMATCH;
        return -EINVAL;
    }

    return 0;
}

static u8 *efuse_wr_buf_dup(struct wr_buf_check_request *chk_req)
{
    u8 *kernel_buf = NULL;

    kernel_buf = (u8 *)kzalloc(chk_req->len, GFP_KERNEL);
    if (!kernel_buf) {
        LOG(LOG_ERROR, EFUSE_MODULE_NAME "kzalloc kernel_buf failed\n");
        return NULL;
    }

    if (copy_from_user(kernel_buf, chk_req->wr_buf, chk_req->len)) {
        LOG(LOG_ERROR, EFUSE_MODULE_NAME "copy_from_user failed\n");
        kfree(kernel_buf);
        return NULL;
    }

    return kernel_buf;
}

static s32 efuse_wr_buf_check(efuse_req_t *req)
{
    struct wr_buf_check_request *chk_req = NULL;
    u8 *efuse_wr_buf = NULL;
    u8 *k_buf = NULL;
    u32 proc_len = 0;
    u32 domain_cnt;

    chk_req = &req->request.wr_buf_req;
    if (chk_req->len == 0 || chk_req->len > EFUSE_WR_BUF_MAX_LEN || (chk_req->len % sizeof(u32) != 0)) {
        LOG(LOG_ERROR, EFUSE_MODULE_NAME "check len(%u) is invalid\n", chk_req->len);
        return -EINVAL;
    }

    k_buf = efuse_wr_buf_dup(chk_req);
    if (!k_buf) {
        return -ENOMEM;
    }

    chk_req->err_id = 0xFFFFFFFF;
    efuse_wr_buf = k_buf;
    /* Check domain_cnt */
    domain_cnt = *(u32 *)efuse_wr_buf;
    if ((domain_cnt == 0) || (domain_cnt >= EFUSE_DOMAIN_CNT)) {
        chk_req->result = WR_BUF_DOMAIN_CNT_ERROR;
        LOG(LOG_ERROR, EFUSE_MODULE_NAME "domain_cnt(%u) is invalid\n", domain_cnt);
        goto out;
    }

    proc_len += sizeof(domain_cnt);
    if (is_proc_len_invalid(proc_len, chk_req)) {
        goto out;
    }

    efuse_wr_buf += sizeof(domain_cnt);

    /* Check each field */
    if (efuse_wr_buf_check_fileds(chk_req, domain_cnt, efuse_wr_buf, proc_len) != 0) {
        goto out;
    }

    chk_req->result = 0;
out:
    kfree(k_buf);
    return 0;
}

static int efuse_single_domain_request(efuse_req_t *req)
{
    u32 domain = req->request.req.domain;
    struct efuse_field_s *field = NULL;
    s32 ret;

    field = efuse_map_get_field_by_id(domain);
    if (field == NULL) {
        LOG(LOG_ERROR, EFUSE_MODULE_NAME "domain(%u) is invalid\n", domain);
        return -ENOENT;
    }

    if (field->burn_stage == LFRO && req->rw == EFUSE_WR_REQ) {
        LOG(LOG_ERROR, EFUSE_MODULE_NAME"Read only field id:0x%x\n", field->id);
        return -EINVAL;
    }

    ret = efuse_rw_field_by_hiss(req, req->rw, req->request.req.data, field);
    if (ret) {
        LOG(LOG_ERROR, EFUSE_MODULE_NAME"domain rw failed\n");
        return ret;
    }

    return 0;
}

static int efuse_domain_request(efuse_req_t *req)
{
    s32 ret;

    ret = efuse_domains_req_para_check(req);
    if (ret) {
        return ret;
    }

    if (req->request.domain_cnt > 1) {
        ret = efuse_multi_domain_request(req);
    } else {
        ret = efuse_single_domain_request(req);
    }

    return ret;
}

static s32 efuse_handle_cmd(efuse_req_t *req, u32 cmd)
{
    s32 ret = 0;

    switch (cmd) {
        case EFUSE_IOCTL_DOMAIN_RW:
            ret = efuse_domain_request(req);
            break;
        case EFUSE_IOCTL_MAP:
            efuse_map_show();
            break;
        case EFUSE_IOCTL_GET_DOMAIN_CNT:
            req->request.domain_cnt = EFUSE_DOMAIN_CNT;
            break;
        case EFUSE_IOCTL_CHECK_WR_BUF:
            ret = efuse_wr_buf_check(req);
            break;
        default:
            ret = -EINVAL;
            break;
    }

    if (ret) {
        LOG(LOG_ERROR, EFUSE_MODULE_NAME "ioctl cmd (0x%x) handle error %d\n", _IOC_NR(cmd), ret);
    }

    return ret;
}

static long efuse_ioctl(struct file *filp, u32 cmd, unsigned long arg)
{
    efuse_req_t req = {0};
    s32 ret;

    if (arg == 0) {
        LOG(LOG_ERROR, EFUSE_MODULE_NAME "arg is NULL\n");
        return -EINVAL;
    }

    mutex_lock(&g_efuse_dev.lock);
    if (copy_from_user(&req, (void __user *)(uintptr_t)arg, sizeof(efuse_req_t))) {
        LOG(LOG_ERROR, EFUSE_MODULE_NAME "copy_from_user error\n");
        ret = -EINVAL;
        goto out;
    }

    /* Check if request is valid */
    if (req.rw != EFUSE_WR_REQ && req.rw != EFUSE_RD_REQ) {
        LOG(LOG_ERROR, EFUSE_MODULE_NAME "invalid reqeust rw_falg %u\n", req.rw);
        ret = -EINVAL;
        goto out;
    }

    ret = efuse_handle_cmd(&req, cmd);
    if (ret) {
        goto out;
    }

    if (copy_to_user((void __user *)(uintptr_t)arg, &req, sizeof(efuse_req_t))) {
        ret = -EINVAL;
    }

out:
    if (req.rw == EFUSE_WR_REQ && ret) {
        LOG(LOG_ERROR, EFUSE_MODULE_NAME "Burning operation failed %d\n", ret);
    }

    mutex_unlock(&g_efuse_dev.lock);
    return ret;
}

const struct file_operations g_efuse_fops = {
    .owner = THIS_MODULE,
    .unlocked_ioctl = efuse_ioctl,
};

static s32 __init efuse_init(void)
{
    mutex_init(&g_efuse_dev.lock);

    if (comm_init_dev(&g_efuse_dev.cdev, &g_efuse_fops, "efuse_dev")) {
        return -ENODEV;
    }

    return 0;
}

static void __exit efuse_exit(void)
{
    comm_cleanup_dev(&g_efuse_dev.cdev);

    return;
}

module_init(efuse_init);
module_exit(efuse_exit);

MODULE_AUTHOR("HiSilicon Technologies Co., Ltd");
MODULE_LICENSE("GPL");
MODULE_DESCRIPTION("efuse driver");
