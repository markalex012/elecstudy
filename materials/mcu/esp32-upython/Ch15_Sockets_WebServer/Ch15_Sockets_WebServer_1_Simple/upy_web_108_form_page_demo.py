import socket

html = """<!DOCTYPE html>
<html><body>
<form>
<input type="text" name="name">
<input type="submit" value="Send">
</form>
</body></html>"""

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
