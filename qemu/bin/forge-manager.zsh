#!/usr/bin/env zsh
set -e

ARCH="$1"
ACTION="$2"

case "$ARCH" in
    c64)
        TARGET_HOST="${ACTION:-10.99.1.2}"
        echo "[SYS] Innesco Framebuffer Sorgente :99 (Hardware Match: 640x480)..."
        # Xvfb ora ?identico alla geometria fisica del MacPro
        Xvfb :99 -screen 0 640x480x24 >/dev/null 2>&1 &
        PID_XVFB=$!
        sleep 1
        
        echo "[SYS] Avvio MOS 8565 Hardware Core (Fullscreen Mode)..."
        # -default pialla i file di configurazione pregressi (niente 2x scale accidentale)
        # -fullscreen forza VICE a occupare tutto lo schermo 640x480 e nasconde la UI
        DISPLAY=:99 x64sc -default -fullscreen -sounddev dummy -remotemonitor -remotemonitoraddress 127.0.0.1:6510 >/dev/null 2>&1 &
        PID_VICE=$!
        sleep 2
        
        echo "[SYS] Trasmissione Nativa 640x480 verso ${TARGET_HOST}:9000..."
        # Grab intero display X11 senza alcuno scaling o padding matematico
        DISPLAY=:99 ffmpeg -nostdin -f x11grab -video_size 640x480 -i :99 -f mpegts -codec:v mpeg1video -b:v 2500k -loglevel quiet - | nc -q 1 "$TARGET_HOST" 9000 || true
        
        kill $PID_VICE $PID_XVFB 2>/dev/null || true
        echo "\n[SYS] Pipeline abbattuta. Memoria liberata."
        ;;
    *)
        echo "Uso: forge-manager c64 [IP_TARGET]"
        ;;
esac
