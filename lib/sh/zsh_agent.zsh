# ==============================================================================
# AI TERMINAL AGENT (Zsh / POSIX Optimized per Qwen2.5-Coder-0.5B su Llama.cpp)
# ==============================================================================

_fetch_ai_cmd() {
    local endpoint_file="/tmp/forge_ai_endpoint"
    local endpoint
    
    # 1. Risoluzione endpoint: priorità al file dinamico, fallback al binding di ambiente
    if [ -f "$endpoint_file" ]; then
        read -r endpoint < "$endpoint_file"
    else
        endpoint="$AI_ENDPOINT"
    fi
    
    [ -z "$endpoint" ] && return 1

    local json_payload=""
    local instruct=""
    local stop_tokens='["<|im_end|>", "<|endoftext|>", "<|file_separator|>"]'

    case "$LBUFFER" in
        "#"*) 
            # COMANDO PURO O GENERAZIONE CODICE RAPIDA
            # Rimuove il '#' iniziale e gli spazi bianchi
            instruct=$(printf "%s\n" "${LBUFFER#"#"}" | sed 's/^[[:space:]]*//')
            
            # cache_prompt=true sfrutta la VRAM per memorizzare le istruzioni di sistema
            # repeat_penalty=1.15 impedisce al modello da 0.5B di entrare in loop infiniti
            json_payload=$(INSTRUCT="$instruct" STOP="$stop_tokens" jq -n 2>/dev/null '
            {
                prompt: ("<|im_start|>system\nSei un terminale POSIX e assistente di codifica C/Assembly. Fornisci SOLO il comando o il codice richiesto, senza markdown, senza spiegazioni e senza blocchi discorsivi.<|im_end|>\n<|im_start|>user\n" + env.INSTRUCT + "<|im_end|>\n<|im_start|>assistant\n"),
                n_predict: 256,
                temperature: 0.1,
                top_k: 30,
                top_p: 0.9,
                repeat_penalty: 1.15,
                cache_prompt: true,
                stop: (env.STOP | fromjson)
            }')
            ;;
            
        "*"*) 
            # SPIEGAZIONE / CONSULTAZIONE TECNICA
            # Rimuove l'*' iniziale per porre una domanda testuale
            instruct=$(printf "%s\n" "${LBUFFER#"*"}" | sed 's/^[[:space:]]*//')
            
            json_payload=$(INSTRUCT="$instruct" STOP="$stop_tokens" jq -n 2>/dev/null '
            {
                prompt: ("<|im_start|>system\nSei un ingegnere software esperto in C e Assembly. Spiega in modo conciso e tecnico. Inizia OGNI riga della tua risposta con un cancelletto (#) per renderla un commento di shell sicuro ed eseguibile.<|im_end|>\n<|im_start|>user\n" + env.INSTRUCT + "<|im_end|>\n<|im_start|>assistant\n"),
                n_predict: 384,
                temperature: 0.3,
                top_k: 40,
                top_p: 0.95,
                repeat_penalty: 1.15,
                cache_prompt: true,
                stop: (env.STOP | fromjson)
            }')
            ;;
            
        *) 
            # FIM (FILL-IN-THE-MIDDLE) / AUTOCOMPLETAMENTO RIGA
            # Completa la riga di comando o la sintassi che stai scrivendo
            json_payload=$(LBUF="$LBUFFER" RBUF="$RBUFFER" STOP='["\n\n", "}", "<|file_separator|>", "<|endoftext|>", "<|im_end|>"]' jq -n 2>/dev/null '
            {
                prompt: ("<|fim_prefix|># terminal command\n" + env.LBUF + "<|fim_suffix|>" + env.RBUF + "<|fim_middle|>"),
                n_predict: 32,
                temperature: 0.0,
                top_k: 1,
                repeat_penalty: 1.0,
                cache_prompt: false,
                stop: (env.STOP | fromjson)
            }')
            ;;
    esac

    [ -z "$json_payload" ] && return 1

    # 2. Chiamata API all'endpoint locale con timeout di sicurezza a 5 secondi
    local response
    response=$(curl -s -X POST --max-time 5.0 "$endpoint" \
        -H "Content-Type: application/json" \
        -d "$json_payload")

    # 3. Parsing della risposta e iniezione nel buffer di Zsh
    if [ -n "$response" ]; then
        local completion
        completion=$(printf "%s\n" "$response" | jq -r '.content // empty' 2>/dev/null)
        
        if [ -n "$completion" ]; then
            case "$LBUFFER" in
                #*|**) LBUFFER="$completion" ;; # Sostituisce l'intera riga se era una query (# o *)
                *)     LBUFFER+="$completion" ;; # Aggiunge il testo al cursore se era autocompletamento FIM
            esac
        fi
    fi

    # Ridisegna l'interfaccia del terminale
    zle redisplay
}

_accept_ai_cmd() {
    zle accept-line
}

# Associazione dei comandi alle funzioni ZLE
zle -N _fetch_ai_cmd
zle -N _accept_ai_cmd

# ==========================================
# ZLE BINDINGS (Scorciatoie da tastiera)
# ==========================================
# Ctrl+F: Invoca l'assistente per autocompletare o generare codice/comandi
bindkey '^F' _fetch_ai_cmd   

# Ctrl+E: Accetta ed esegue immediatamente la riga di comando corrente
bindkey '^E' _accept_ai_cmd
