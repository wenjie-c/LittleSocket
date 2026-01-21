#include <LittleSocket.hpp>

LittleSocket::LittleSocket(int port) {
  stop = false;
  if ((sock_listen = socket(AF_INET, SOCK_STREAM, 0)) < 0)
    throw Socket_Exception("Socket creation error");

  memset(&internet_socket_address, 0, sizeof(internet_socket_address));
  internet_socket_address.sin_family = AF_INET;
  internet_socket_address.sin_addr.s_addr = htonl(INADDR_ANY);
  internet_socket_address.sin_port = htons(port);

  if ((bind(sock_listen, (struct sockaddr *)&internet_socket_address,
            sizeof(internet_socket_address))) < 0)
    throw Socket_Exception("Binding error.");
}

unique_ptr<Connection> LittleSocket::listen() {
  if (::listen(sock_listen, 3) < 0)
    throw Socket_Exception("Error on listenning");
  printf("Listenning on socket %i ...\n", sock_listen);
  int sock_cnx = accept(sock_listen, NULL, NULL);
  return unique_ptr<Connection>(new Connection(sock_cnx));
}

void LittleSocket::listenLoop(
    std::function<void(unique_ptr<Connection>)> callback, int loop) {
  if (loop == 0)
    while (!stop)
      callback(this->listen());
  else
    for (int i = 0; i < loop; i++) {
      callback(this->listen());
    }
}

void LittleSocket::close() {
  ::close(sock_listen);
  stop = true;
}

LittleSocket::~LittleSocket() {
  if (!stop)
    close();
}

Connection::Connection(int cnx) {
  sock_cnx = cnx;
  closed = false;
}

string Connection::read() const {
  char request[MAX_BUFFER] = {0};
  int ret;
  ret = ::read(sock_cnx, request, sizeof(request));
  printf("%i bytes received on socket connection %i.\n", ret, sock_cnx);
  request[ret] = '\0';
  return string(request);
}

void Connection::write(const char *response) {
  size_t lenght = strlen(response);
  printf("Sending %i bytes on socket connection %i.\n", lenght, sock_cnx);
  ::write(sock_cnx, response, lenght);
}

void Connection::close() {
  ::close(sock_cnx);
  closed = true;
}

Connection::~Connection() {
  if (!closed)
    close();
}