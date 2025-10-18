#!/usr/bin/env python3
import argparse, yaml, socket, time, threading, subprocess, sys, os
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / 'simulator'))

def load_scenario(path):
    with open(path) as f:
        return yaml.safe_load(f)

def metrics_sender(scen, udp_host='127.0.0.1', udp_port=17000):
    s = socket.socket(socket.AF_INET, socket.SOCK_DGRAM)
    for ev in scen.get('timeline', []):
        time.sleep(ev.get('delay', 1))
        msg = f"rssi:{ev.get('rssi', -60)},loss:{ev.get('loss',0.0)},jitter:{ev.get('jitter',0)},rtt:{ev.get('rtt',50)},throughput:{ev.get('throughput',1000)}"
        print('[sim] send metrics ->', msg)
        s.sendto(msg.encode(), (udp_host, udp_port))
    s.close()

def run_backend():
    p = subprocess.Popen([sys.executable, str(ROOT / 'simulator' / 'server.py')])
    return p

def run_client(duration=10):
    p = subprocess.Popen([sys.executable, str(ROOT / 'simulator' / 'client.py'), '--duration', str(duration)])
    return p

def main():
    parser = argparse.ArgumentParser()
    parser.add_argument('--scenario', required=True)
    args = parser.parse_args()
    scen = load_scenario(args.scenario)
    backend = run_backend()
    time.sleep(0.5)
    # start sending metrics in background
    ms = threading.Thread(target=metrics_sender, args=(scen,))
    ms.start()
    # run a short client test
    client = run_client(duration=scen.get('duration',10))
    client.wait()
    ms.join()
    backend.terminate()
    backend.wait()

if __name__=='__main__':
    main()
