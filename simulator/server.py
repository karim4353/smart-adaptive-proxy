#!/usr/bin/env python3
import socket, threading
HOST='127.0.0.1'
PORT=16000
def handle(conn):
    try:
        while True:
            data = conn.recv(4096)
            if not data: break
            # echo back
            conn.sendall(data)
    finally:
        conn.close()

s = socket.socket()
s.setsockopt(socket.SOL_SOCKET, socket.SO_REUSEADDR, 1)
s.bind((HOST, PORT))
s.listen(5)
print('[server] listening', HOST, PORT)
while True:
    c,a = s.accept()
    threading.Thread(target=handle, args=(c,)).start()
