# Playbooks (YAML)

A playbook configures policy actions based on link metrics.

Example `examples/sample_playbooks/aggressive_retransmit.yaml`:
```yaml
when:
  rssi_lt: -85
  packet_loss_gt: 0.1
actions:
  - set_compression: false
  - increase_retransmit: true
  - preferred_cipher: AES-GCM
```

See examples/sample_playbooks for more samples.
