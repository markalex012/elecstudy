import socket

addr = socket.getaddrinfo("0.0.0.0", 80)[0][-1]
s = socket.socket()
s.bind(addr)
s.listen(1)

print("Listening on", addr)

while True:
    cl, client_addr = s.accept()
    print("Client connected from", client_addr)
    cl.send(b"HTTP/1.0 200 OK\r\nContent-type: text/plain\r\n\r\nHello from ESP32 MicroPython")
    cl.close()
