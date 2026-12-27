import socket

addr = socket.getaddrinfo("0.0.0.0", 80)[0][-1]
s = socket.socket()
s.bind(addr)
s.listen(1)

while True:
    cl, client_addr = s.accept()
    request = cl.recv(1024)
    print("Request:", request)
    cl.send(b"HTTP/1.0 200 OK\r\nContent-type: text/plain\r\n\r\nQuery string demo")
    cl.close()
