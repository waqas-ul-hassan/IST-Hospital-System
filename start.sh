#!/usr/bin/env bash
set -euo pipefail

export DISPLAY="${DISPLAY:-:0}"
export QT_QPA_PLATFORM="${QT_QPA_PLATFORM:-xcb}"
PORT="${PORT:-7860}"

rm -f /tmp/.X0-lock /tmp/.X11-unix/X0

Xvfb "$DISPLAY" -screen 0 1366x860x24 -ac +extension GLX +render -noreset &

for _ in $(seq 1 30); do
    if [ -S /tmp/.X11-unix/X0 ]; then
        break
    fi
    sleep 0.2
done

openbox &
sleep 0.5

x11vnc -display "$DISPLAY" -forever -shared -nopw -rfbport 5900 -listen 127.0.0.1 -quiet &

(
    while true; do
        ./AlNoorHospital || true
        sleep 1
    done
) &

exec websockify --web=/usr/share/novnc "$PORT" 127.0.0.1:5900
