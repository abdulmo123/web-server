Build my own Web Server from scratch in C


What is a Web Server?
- HTTP = Hypertext Transfer Protocol
- server that listens for connections from clients and responds to them
- client makes those requests using protocol known as HTTP
- HTTP is text based (human readable)
- Original HTTP specification (1991), didn't have a version number but was renamed later to HTTP/0.9 to differentiate it from HTTP/1.0
- First full formal HTTP specification is HTTP/1.1 (aka RFC2616 from 1999)

Sockets
- abstraction provided by OS's to enable communication between different processes (either on same machine or over network)
- act as endpoints in a 2-way communication channel -- so when 2 machines/apps need to talk to each other (over internet or local network), each side of that communication will create a socket
- software construct that wraps a combination of a protocol (TCP/UDP), an IP address, and a port number - the OS then uses this combo to route messages approriately

![alt text](images/osi_model.png)

- Sockets primarly operate at the Transport Layer (Layer 4) in the OSI (Open Systems Interconnection) Model
- The Application Layer (Layer 7) -- [ex: web browser or backend service] -- calls down to the Socket API asking it to send or receive data
- The socket then wraps data into TCP or UDP segments, adds some headers, and then sends it to the Network Layer (Layer 3) which deals with the IP routing

![alt text](images/client-server.png)

- Sockets provides a clean interface between app logic and underlying network stack and shields developer from the complexities of routing, package fragmentation, re-transimission, etc ...


TCP vs UDP 
- TCP = Transmission Control Protocol 
    - connection-oriented
    - reliable, ordered, error-checked data transmission
    - before data sent, 3-way handshake performed to establish connection involving exchange of SYN and ACK packets - guarantees both sides are ready
    - SYN packets = synchronize 
    - ACK packets = acknowledge
    - 3-way handshake in 3 steps:
        1. SYN = client initiates connection by sending SYN packet to server to request connection
        2. SYN-ACK = servers responds with SYN-ACK packet -- ACK part acknowledges the client's SYN by including seq # that is one greater than client's original seq # - SYN part is the server's own request to synchronize seq # for the connection
        3. ACK = client sends a final ACK packet to acknowledge the server's SYN ==> TCP CONNECTION ESTABLISHED!
    - TCP used by apps like web browsing, database access, file transfers, emails, etc...

![alt text](images/tcp.png)


- UDP = User Datagram Protocol
    - connectionless
    - unreliable
    - sends datagrams to target IP and port without a handshake
    - no guarantee of delivery, ordering, or integrity
    - faster and more lightweight
    - more ideal for real-time applications like video streaming 

![alt text](images/tcp_v_udp.png)


Socket Lifecycle
- On server side, sockets follow specific lifecycle
    1. creation of listening socket (bound to specific IP address and port) - this socket doesn't engage in communication directly but instead waits for incoming client connections
    2. when client initiates connection, server accepts it creating a new socket instance dedicated to that specific client and original socket continues to listen for new incoming requests
    3. new socket becomes channel thru which all communication with that specific client occurs -- this enables a server to handle many different clients concurrently (each with its own socket)
    * In synchronous setups -- handled with multithreading/multiprocessing

- On client side:
    1. client creates socket and initiates a connection to server's IP and port 
    2. if using TCP - initiates 3-way handshake
    3. once connected, client can write to and read from the socket

- After communcation ends, client and server are expected to close the socket to free up system resources and prevent memory leaks

![alt text](images/socket_lifecycle.png)
![alt text](images/socket_diagram.png)