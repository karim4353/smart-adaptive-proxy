Simulator for radio link and simple client/server.

Usage:
python3 simulator/sim_radio.py --scenario simulator/scenarios/fading.yaml

The simulator will:
- start a simple backend server (simulator/server.py)
- start a client that connects to the proxy (simulator/client.py) and sends messages
- emit radio metrics to the proxy via UDP (default port 17000)

TODO: optional netem integration (requires sudo) to manipulate kernel qdisc.
