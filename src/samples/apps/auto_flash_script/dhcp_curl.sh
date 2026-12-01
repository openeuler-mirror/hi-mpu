#!/bin/bash
# Copyright © Hisilicon Technologies. Co, Ltd. 2026-2026. All rights reserved

set -e
if [ "$1" = "bound" ] || [ "$1" = "renew" ]; then
    echo "====================================="
    echo "[DHCP Lease Acquired - iPXE Mode]"
    echo "Interface   : $interface"
    echo "IP Address  : $ip"
    echo "Bootfile    : $boot_file"
    echo "====================================="

    ifconfig $interface $ip netmask $subnet up
    if [ -n "$router" ]; then
        for r in $router; do
            route add default gw $r dev $interface
        done
    fi

    if [ -z "$boot_file" ]; then
        echo "[ERROR] DHCP server did not provide a bootfile."
        exit 1
    fi

    case "$boot_file" in
        http://*|https://*)
            URL="$boot_file"
            ;;
        *)
            echo "[ERROR] Bootfile is not a valid HTTP/HTTPS URL: $boot_file"
            echo "[ERROR] Ensure the DHCP server's iPXE policy is configured correctly."
            exit 1
            ;;
    esac

    echo "[INFO] Commencing strict HTTP download from: $URL"

    curl -f -o "/flash_script.sh" "$URL"

    if [ $? -eq 0 ]; then
        echo "[SUCCESS] Payload downloaded to /flash_script.sh"
        chmod +x "/flash_script.sh"
    else
        echo "[ERROR] Curl failed to download $URL"
        exit 1
    fi
fi