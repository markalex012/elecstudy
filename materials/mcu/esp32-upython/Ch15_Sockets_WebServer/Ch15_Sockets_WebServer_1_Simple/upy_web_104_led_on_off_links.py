import socket

html = """<!DOCTYPE html>
<html><body>
<h1>LED Control</h1>
<a href="/on">ON</a><br>
<a href="/off">OFF</a>
</body></html>"""

addr = socket.getaddrinfo("0.0.0.0", 80)[0][-1]
s = socket.socket()
s.bind(addr)
s.listen(1)

while True:
    cl, client_addr = s.accept()
    request = cl.recv(1024)
    print(request)
    cl.send(b"HTTP/1.0 200 OK\r\nContent-type: text/html\r\n\r\n")
    cl.send(html)
    cl.close()
