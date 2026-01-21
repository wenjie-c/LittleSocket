# LittleSocket
LittleSocket is a little abstration layer over POSIX's socket.
At the moment, it only has server functionality implemented.

# TODO
+ Implement client functionality.

# Usage
You have two options:
+ Copy this source code to you project and include the header.
+ Build statically the library: `cmake . -B build`, `cd build` and `make`, copy and paste the `.a` file to your project library directory and link it in your `CmakeLists.cpp`:
```
target_link_libraries(your_project PRIVATE LittleSocket);
```

# Client example
You can use this client written in python for testing:
```py
import socket
host = "192.168.1.3"
port = 9042

with socket.socket(socket.AF_INET, socket.SOCK_STREAM) as s:
 s.connect((host,port))
 s.sendall(b'Hello world!')
 data = s.recv(1024)
 print(data)

```