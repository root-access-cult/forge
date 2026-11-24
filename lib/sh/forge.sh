# ==============================================================================
# forge — wrapper interattivo. I binari POSIX restano in ~/.local/bin
# ==============================================================================
forge() {
    _cmd="${1:-help}"
    [ "$#" -gt 0 ] && shift
    case "$_cmd" in
        new)
            command forge_new "$@" || return 1
            _cd="${FORGE_CD_TARGET:-$HOME/.cache/forge/cd_target}"
            if [ -f "$_cd" ]; then
                _d=$(cat "$_cd")
                [ -d "$_d" ] && cd "$_d" && printf '[+] Progetto: %s\n' "$_d"
            fi ;;
        build)  command pd_compile "${1:-$PWD}" ;;
        env)    command pd_build_env "${1:-$PWD}" ;;
        tags)   command forge-tags "${1:-$PWD}" ;;
        root)   command forge-project-root "${1:-$PWD}" ;;
        deploy)
            if [ "$#" -eq 0 ]; then command forge_deploy "$PWD"
            else command forge_deploy "$@"; fi ;;
        run)
            #posix/basic -> esecuzione locale; bare-metal -> serve il flash
            _r=$(command forge-project-root "${1:-$PWD}") || return 1
            _a=$(cat "$_r/.forge_target" 2>/dev/null)
            case "$_a" in
                rp2040|rp2350|pico-cluster)
                    printf '[!] %s è bare-metal: usa "forge deploy . <pico1|pico2>"\n' "$_a"
                    return 1 ;;
            esac
            command forge_deploy "$_r" "${FORGE_RUN_DEST:-macpro}" ;;
        crt)
            _r=$(command forge-project-root "${1:-$PWD}") || return 1
            command forge_deploy "$_r" crt ;;
        probe)
            _t="${1:-pizero}"
            _c="${FORGE_DEST_CONF:-$HOME/.config/forge/destinations.conf}"
            _h=$(awk -F: -v d="$_t" '$1==d{print $3}' "$_c" 2>/dev/null)
            case "$_h" in ''|-) _h="$_t" ;; esac
            printf '[*] probe %s (%s)...\n' "$_t" "$_h"
            if timeout "$(( ${FORGE_SSH_TIMEOUT:-10} + 5 ))" ssh -o ConnectTimeout="${FORGE_SSH_TIMEOUT:-10}" -o BatchMode=yes -q "$_h" 'echo OK; uname -m; command -v openocd || echo NO_OPENOCD'; then
                printf '[+] %s raggiungibile\n' "$_t"
            else
                printf '[!] %s non risponde (timeout o auth)\n' "$_t"; return 1
            fi ;;
        dest)
            if [ -f "${FORGE_DEST_CONF:-$HOME/.config/forge/destinations.conf}" ]; then
                grep -v '^#' "${FORGE_DEST_CONF:-$HOME/.config/forge/destinations.conf}" \
                | awk -F: 'NF>1{printf "  %-12s %-8s %-10s %s\n",$1,$2,$3,$4}'
            else printf '[-] destinations.conf non trovato\n'; return 1; fi ;;
        edit)
            _r=$(command forge-project-root "${1:-$PWD}") || return 1
            cd "$_r" || return 1
            "${FORGE_EDITOR:-vim}" ;;
        help|*)
            cat <<'H'
forge new <nome|.> <arch> [mode]   forgia un progetto (mode libero: c asm dual-asm bas…)
forge build [dir]                  compila in container -> artifacts/
forge env   [dir]                  costruisce solo l'immagine del progetto
forge deploy [dir] [dest]          deploy su destinazione (vedi: forge dest)
forge run   [dir]                  installa + esegue localmente
forge crt   [dir]                  installa + esegue sul CRT
forge dest                         elenca le destinazioni disponibili
forge probe [dest]                 verifica raggiungibilita + openocd
forge tags | root | edit [dir]     editor support
H
            ;;
    esac
}
