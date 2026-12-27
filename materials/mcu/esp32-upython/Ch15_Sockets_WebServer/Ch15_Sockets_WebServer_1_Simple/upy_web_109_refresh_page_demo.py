import socket

html = """<!DOCTYPE html>
<html><head><meta http-equiv="refresh" content="2"></head>
<body><h1>Auto Refresh</h1></body></html>"""

addr = socket.getaddrinfo("0.0.0.0", 80)[0][-1]
s = socket.socket()
s.bind(addr)
s.listen(1)

while True:
    cl, _ = s.accept()
    cl.recv(1024)
    cl.send(b"HTTP/1.0 200 OK\r\nContent-type: text/html\r\n\r\n")
    cl.send(html)
    cl.close()
