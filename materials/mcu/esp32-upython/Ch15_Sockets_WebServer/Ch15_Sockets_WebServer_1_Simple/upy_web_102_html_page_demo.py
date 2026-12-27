import socket

html = """<!DOCTYPE html>
<html><body><h1>ESP32 Page</h1><p>Hello Mark and Mike</p></body></html>"""

addr = socket.getaddrinfo("0.0.0.0", 80)[0][-1]
s = socket.socket()
s.bind(addr)
s.listen(1)

print("Server ready")

while True:
    cl, client_addr = s.accept()
    cl.recv(1024)
    cl.send(b"HTTP/1.0 200 OK\r\nContent-type: text/html\r\n\r\n")
    cl.send(html)
    cl.close()
