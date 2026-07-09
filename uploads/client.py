
import socket 
import sys 
 
try:
    s = socket.socket(socket.AF_INET, socket.SOCK_STREAM)
    print ("Socket successfully created")
except socket.error as err:
    print ("socket creation failed with error %s" %(err))
 

port = 94
 
try:
    host_ip = socket.gethostbyname('localhost')
except socket.gaierror:
 

    print ("there was an error resolving the host")
    sys.exit()
 

s.connect((host_ip, port))
 
print ("the socket has successfully connected to server on port == %s" %(host_ip))

a = input("Enter first number: ")
b = input("Enter second number: ")

MESSAGE = a + " " + b
s.send(MESSAGE.encode('utf-8'))

data = s.recv(1024)
print("Result from server:", data.decode())

s.close()
