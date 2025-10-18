# Architecture (overview)

ASCII diagram:

Client --> [Proxy TCP/Radio (user-space)] --> Radio IF
                          |
                          +--> Decision Engine (rules / playbooks)
                          +--> Metrics Exporter (/metrics)
                          +--> TLS adapter (select cipher suites)

See src/ for code. Placeholder SVGs may be added.

TODO: add SysML sequence diagrams and a full datapath SVG.
