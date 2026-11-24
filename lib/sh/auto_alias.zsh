# ==============================================================================
# FORGE CLUSTER - ALIAS & WRAPPERS (~/.config/zsh/auto_alias.zsh)
# ==============================================================================

# Wrapper interattivo per lo scaffolding
forge-new() {
    command forge_new "$@"
    local RET=$?
    
    if [ $RET -eq 0 ] && [ -f /tmp/.forge_cd_target ]; then
        local TARGET_DIR="$(cat /tmp/.forge_cd_target)"
        cd "$TARGET_DIR" || return
        rm -f /tmp/.forge_cd_target
    fi
    return $RET
}

# Wrapper per la compilazione
pd-compile() {
    command pd_compile "$@"
}

# Wrapper per il deployment
forge-deploy() {
    command forge_deploy "$@"
}
