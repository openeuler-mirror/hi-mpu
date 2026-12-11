#!/bin/sh
# state-lib.sh -- 只读根 + 状态分区（无 overlay）公共函数
# 由 /usr/sbin/state-setup 与 /usr/sbin/state-init 引用。

STATE_MNT=/data
IDENTITY_FILES="passwd shadow group gshadow"
TAG="state"

say()  { echo "[$TAG] $*"; }
warn() { echo "[$TAG] WARN $*" >&2; }
die()  { echo "[$TAG] FATAL $*" >&2; exit 1; }

is_mounted() { grep -q " $1 " /proc/mounts; }
no_overlay() { ! grep -q ' overlay ' /proc/mounts; }
root_is_ro() { awk '$2=="/" && $4 ~ /^ro(,|$)/ {f=1} END{exit !f}' /proc/mounts; }

hash_file() {
    if command -v sha256sum >/dev/null 2>&1; then
        sha256sum "$1" | cut -d' ' -f1
    else
        openssl dgst -sha256 -r "$1" | cut -d' ' -f1
    fi
}

bind_one() {
    _b_src=$1; _b_dst=$2
    is_mounted "$_b_dst" && return 0
    [ -e "$_b_dst" ] || { warn "mountpoint missing: $_b_dst"; return 1; }
    [ -e "$_b_src" ] || { warn "source missing: $_b_src"; return 1; }
    mount --bind "$_b_src" "$_b_dst" || { warn "bind failed: $_b_src -> $_b_dst"; return 1; }
    return 0
}

identity_dir() { echo "$STATE_MNT/identity"; }

do_seal() {
    _d=$(identity_dir)
    mkdir -p "$_d" || return 1
    _t="$_d/.sealed.new"
    : > "$_t" || return 1
    for _f in $IDENTITY_FILES; do
        [ -f "$_d/$_f" ] || { warn "seal: missing $_f"; rm -f "$_t"; return 1; }
        _h=$(hash_file "$_d/$_f")
        [ -n "$_h" ] || { warn "seal: no sha256 tool"; rm -f "$_t"; return 1; }
        printf '%s  %s\n' "$_h" "$_f" >> "$_t" || return 1
    done
    chmod 600 "$_t"
    mv -f "$_t" "$_d/.sealed"
    chmod 600 "$_d/.sealed"
    sync
    say "seal ok"
}

# 0 = 一致, 1 = 被改/缺失, 2 = 未初始化
do_verify() {
    _d=$(identity_dir)
    [ -f "$_d/.sealed" ] || return 2
    _bad=0
    while read -r _want _name; do
        [ -n "$_name" ] || continue
        _got=$(hash_file "$_d/$_name") || _got=""
        [ "$_want" = "$_got" ] || { warn "tampered: $_name"; _bad=1; }
    done < "$_d/.sealed"
    for _f in $IDENTITY_FILES; do
        [ -f "$_d/$_f" ] || { warn "missing: $_f"; _bad=1; }
    done
    return $_bad
}

# set_password <user> <plain>：写 /data/identity/shadow 并重封条
set_password() {
    _u=$1; _p=$2
    _d=$(identity_dir) || return 1
    [ -d "$_d" ] || return 1
    command -v openssl >/dev/null 2>&1 || return 1
    _h=$(openssl passwd -6 "$_p") || return 1
    _days=$(( $(date +%s) / 86400 ))
    awk -F: -v u="$_u" -v h="$_h" -v d="$_days" '
        BEGIN{OFS=":"}
        $1==u { $2=h; $3=d; $4=0; $5=99999; $6=7; found=1 }
        { print }
        END{ exit(found?0:1) }' "$_d/shadow" > "$_d/shadow.new" || { rm -f "$_d/shadow.new"; return 1; }
    chmod 600 "$_d/shadow.new"
    cat "$_d/shadow.new" > "$_d/shadow" || { rm -f "$_d/shadow.new"; return 1; }
    rm -f "$_d/shadow.new"
    sync
    do_seal || return 1
    return 0
}
