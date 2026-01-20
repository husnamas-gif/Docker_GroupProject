import socket

HOST = 'python-server'
PORT = 5001

s = socket.socket(socket.AF_INET, socket.SOCK_STREAM)
s.connect((HOST, PORT))
s.send(b"GET")

data = s.recv(1024)
print("Latest points from Python server:", data.decode())

s.close()
