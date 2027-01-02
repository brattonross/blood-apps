#!/usr/bin/env bash
set -euo pipefail
cd "$(dirname "$0")"

BLOOD="${BLOOD_BIN:-$(command -v blood 2>/dev/null || true)}"
[[ -n "$BLOOD" ]] || BLOOD="$HOME/.blood/bin/blood"
FILES=(bshell_shim.c main.blood status.blood bshell_tests.blood package.blood)

file_hash() {
    sha256sum "${FILES[@]}" | sha256sum | cut -d' ' -f1
}

last="$(file_hash)"
printf 'bshell hot reload watching %s\n' "${FILES[*]}"
while true; do
    sleep 0.3
    cur="$(file_hash)"
    [[ "$cur" == "$last" ]] && continue
    sleep 0.12
    last="$(file_hash)"
    printf '\n[reload] change detected, building...\n'
    if "$BLOOD" build bshell.main -o bshell.next; then
        mv -f bshell.next bshell
        install -m755 bshell "$HOME/.local/bin/bshell"
        if "$HOME/.local/bin/bshell" ipc call shell reload; then
            printf '[reload] applied\n'
        else
            printf '[reload] built; bshell is not running\n'
        fi
    else
        printf '[reload] build failed; keeping the running shell\n'
        rm -f bshell.next
    fi
done
