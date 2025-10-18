# Testing plan

- Unit tests for decision engine (python)
- Integration: run proxy + simulator scenario and assert that metrics improve after adaptation
- Bench: tools/benchmark.sh collects p50/p95/p99 and PDR

Metrics to collect:
- p50/p95/p99 latency
- PDR (packet delivery rate)
- queue sizes and drops
- decision events timeline

TODO: add hardware-in-the-loop validation checklist.
