#ifndef LITTLESOCKET_HPP
#define LITTLESOCKET_HPP

#include <cstddef>
#include <exception>
#include <iostream>
#include <memory>
#include <string>
#include <sys/socket.h>
#include <sys/types.h>
#include <netinet/in.h>
#include <unistd.h>
#include <cstring>
#include <functional>

using namespace std;
// 8 KiB
#define MAX_BUFFER 65536

class Socket_Exception : std::exception
{
    public:
    Socket_Exception(const char *message) : message(message) {}

    virtual const char *what() const throw()
    {
        return message;
    }

    const char *message;
};

/**
 * @brief Object wrapping a socket connection.
 * 
 */
struct Connection{
    int sock_cnx;
    bool closed;

    Connection(int cnx);
    string read() const;
    void write(const char * response);
    void close();
    ~Connection();
};

/**
 * @brief Socket Listener object.
 * 
 */
class LittleSocket{
    protected:
    int sock_listen;
    struct sockaddr_in internet_socket_address;
    
    public:
    bool stop;
    LittleSocket(int port);
    /**
     * @brief Listen once and return socket connection.
     * 
     * @return unique_ptr<Connection> 
     */
    unique_ptr<Connection> listen();

    /**
     * @brief Listen multiple times and execute a callback for every Connection.
     * 
     * @param callback 
     * @param loop How many tims it is going to allow connection, 0 means infinite. You can break it by setting "stop" boolean to true using a signal.
     */
    void listenLoop(std::function<void(unique_ptr<Connection>)> callback, int loop = 0);
    
    void close();
    ~LittleSocket();
};

#endif // LITTLESOCKET_HPP