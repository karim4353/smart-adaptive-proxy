#!/usr/bin/env python3
import yaml, sys
play = {
  'when': {'rssi_lt': -80, 'packet_loss_gt': 0.1},
  'actions': [{'set_compression': False}, {'increase_retransmit': True}, {'preferred_cipher': 'AES-GCM'}]
}
print(yaml.dump(play))
