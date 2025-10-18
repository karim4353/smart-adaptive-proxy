# smart-adaptive-proxy-starter

Prototype POC: **Adaptive TCP/Radio Proxy** (C user-space proxy + Python simulator)

**Quick pitch**: a lightweight user-space TCP/Radio proxy that adapts buffering, retransmit behavior,
compression and cipher selection depending on link quality and message criticality. Includes a Python-based
radio simulator for offline testing.

AVERTISSEMENT : Ce dépôt contient un prototype destiné aux tests en laboratoire avec données simulées. Ne pas utiliser pour émettre des signaux RF en extérieur sans autorisations réglementaires et contrôles de sécurité. Les clés et certificats doivent être des placeholders et ne jamais être commités.

Quickstart (5-10 min)
1. unzip smart-adaptive-proxy-starter.zip -d smart-adaptive-proxy
2. cd smart-adaptive-proxy
3. build proxy (host)
   cd src
   make
   cd ..
4. start local demo (fallback mode)
   chmod +x tools/run_local_demo.sh
   ./tools/run_local_demo.sh

This project is strictly experimental and defensive. See docs/safety.md for more details.

