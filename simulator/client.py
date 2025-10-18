#!/usr/bin/env python3
import socket, time, argparse
parser = argparse.ArgumentParser()
parser.add_argument('--duration', type=int, default=10)
parser.add_argument('--server', default='127.0.0.1:15000')
args = parser.parse_args()
host,port = args.server.split(':')
port = int(port)
end = time.time()+args.duration
s = socket.socket()
s.connect((host, port))
print('[client] connected to proxy', host, port)
count=0
while time.time() < end:
    # send some messages; prefix 0x01 marks critical messages in proxy logic
    msg = (b'\x01' if count%5==0 else b'\x00') + b'HELLO %d' % count
    s.sendall(msg)
    data = s.recv(4096)
    # print short
    print('[client] rcv', data[:32])
    count+=1
    time.sleep(0.2)
s.close()
