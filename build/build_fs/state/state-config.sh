#!/bin/bash
# state-config.sh -- 构建期应用 /etc/state.conf
#
# 由 build_hi309x_ext4.sh 在 prepare_readonly_rootfs 里 source 并调用：
#   state_apply_build "$TEMP_CPIO_UNPACKER_DIR" "$WORKING_DIR/state/state.conf"

state_apply_build() {
    _root=$1
    _conf=$2

    [ -f "$_conf" ] || { echo "[state-config] missing $CONF" >&2; return 1; }
    install -m 644 "$_conf" "$_root/etc/state.conf"
    mkdir -p "$_root/etc/state.tmpl"

    # 1) seed：先把镜像里的原始文件另存为模板（必须在 link 之前）
    while read -r _type _target _source _mode; do
        case "$_type" in ''|'#'*) continue ;; esac
        [ "$_type" = "seed" ] || continue
        _tpl="$_root/etc/state.tmpl/$(basename "$_target")"
        if [ -f "$_root$_target" ]; then
            cp -p "$_root$_target" "$_tpl"
        else
            : > "$_tpl"
        fi
        chmod 644 "$_tpl"
    done < "$_conf"

    # 2) link：替换为指向状态区的软链
    while read -r _type _target _source _mode; do
        case "$_type" in ''|'#'*) continue ;; esac
        [ "$_type" = "link" ] || continue
        rm -f "$_root$_target"
        ln -s "$_source" "$_root$_target"
        [ -L "$_root$_target" ] || {
            echo "[state-config] ASSERT FAIL: $_target 不是软链" >&2
            return 1
        }
    done < "$_conf"

    # 3) bind/tmpfs 的源目录在镜像里建占位（实际数据在 /data）
    while read -r _type _target _source _mode; do
        case "$_type" in ''|'#'*) continue ;; esac
        case "$_type" in
            bind)  mkdir -p "$_root$_source" ;;
            tmpfs) mkdir -p "$_root$_target" ;;
        esac
    done < "$_conf"

    echo "[state-config] applied $(grep -vc '^[[:space:]]*\(#\|$\)' "$_conf") rules"
    return 0
}
