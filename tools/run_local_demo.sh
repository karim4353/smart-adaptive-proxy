#!/usr/bin/env bash
set -e
ROOT="$(cd "$(dirname "$0")/.." && pwd)"
cd "$ROOT/src"
echo "[demo] building proxy (host)"
make
cd "$ROOT"
echo "[demo] starting proxy in background"
./src/proxy &> logs/proxy.log &
PROXY_PID=$!
sleep 0.5
echo "[demo] launching simulator (fading scenario)"
python3 simulator/sim_radio.py --scenario simulator/scenarios/fading.yaml &> logs/sim.log
echo "[demo] simulator finished"
sleep 0.5
echo "[demo] proxy logs (last 40 lines):"
tail -n 40 logs/proxy.log || true
echo "[demo] metrics at http://127.0.0.1:9100/metrics"
echo "[demo] bring down proxy"
kill $PROXY_PID || true
