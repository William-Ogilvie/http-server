#include <cerrno>
#include <cstring> // std::strerror
#include <iostream>
#include <netinet/in.h> // IPPROTO_TCP
#include <sys/socket.h> // socket(), bind(), listen(), setsockopt()
#include <unistd.h>     // ::close

/*
  For man to look up sections its man -f getsockopt, and then you can just do
  man 2 getsocopt. From man 2 socket: Domain arugment is communication domain
  which is the protcol family for communication, we are going to use IPv4
    AF_INET: IPv4 Internet protocols

    Socket comes with a type which specifies communication semantics, we are
    going to use SOCK_STEAM
    SOCK_STREAM: two-way, connection based byte stream
    Socket also has a protocol argument which is the protcol to use with
    the socket, generally you can just use 0 which is the default
    as most of the time there is only one protocol to actually use. In our case
    this should be TCP which we will check.

    return value of -1 indicates error

    from man 7 socket:
    SO_PROTOCOL: retrieves the socket protocol as an integer, returning a value
    such as IPPROTO_SCTP
    SOL_SOCKET seems to be the default socket level unless
    you have manually set it with setsockopt(2)
    the arugments for int getsockopt(int sockfd, int level, int optname, void
  optval[restrict *.optlen], socklen_t *restrict optlen) are as follows: sockfd
  is just the socket file descriptor, level is the socket level, optname is the
  protcol you are after void *optval is the memory address buffer where you
  write the answer socklen_t *optlen is eseentially the buffer size for safety
  (so if you only have a 4 byte buffer but the actual socket is 8 bytes then you
  get an error) but it will also override the value here with the true number of
  bytes placed into the buffer.


  From man 2 bind:

  Basically when you just create a socket(2) it doesn't have an address assigned
  to it which is what we need bind for. The address is specified by addr,
  addrlen will be the size in bytes of the address structure pointed to by addr.
  This is called "assigning a name to a socket".

  The actual structure passed for the addr argument depends on the address
  family, the general structure is:

  struct sockaddr {
    sa_family_t sa_family;
    char        sa_data[14];
  }

  This is to avoid compiler warnings because different families have different
  structures, this is supposedly because there didn't use to be void* in C which
  is just a pointer to basically anything (which is what you need) so there is
  a generic struct defined in advance that can accept whatever is needed, this
  then means we need to do a reinterpret_cast so that we are technically passing
  a sockaddr even though it won't be the same structure

  From man htons:

  The htons() funciton converts the unsigned short integer hostshort from byte
  order to network byte order. (basically from litte endian to big endian
  because the CPU use litte endian (so least sig byte first) but the internet
  runs on big endian (so most sig byte first)).

  From man 2 listen:

  listen() marks the socket referred to by sockfd (socket of type SOCK_STREAM or
  SOCK_SEQPACKET) as a pssive socket, so a socket that can be used to accept
  incoming connection requests using accept(2). backlog is essentially the max
  length of the queue of pending connections for sockfd. If the queue is full
  the client gets an error with an indication of ECONNREFUSED or, if the
  underlying protocol supports retransmission, the request may be ignored so
  that a later reattempt at connection succeeds.

  From man 2 accept:

  The accept() system call is used with connection-based socket types
  (SOCK_STREAM, SOCK_SEQPACKET). It extracts the first connection request on the
  queue of pending connections for the listening socket, sockfd, creates a new
  connected socket, and returns a new file descriptor referring to that socket.
  The newly created socket is not in the listening state. Teh original socket
  sockfd is unaffected by this call.

  The argument sockfd is a socket that has been created with socket(2), bound to
  a local address with bind(2), and is listening for connections after a
  listen(2).

  The argument addr is a pointer to a sockaddr structure. This structure is
  filled in with the address of the peer socket, as known to the communications
  layer. The exact format of the address returned addr is dtermined by the
  socket's address family. When addrr is NULL, nothing is filled in; in this
  case, addrlen is not used and should also be NULL.

  The addrlen arguemtn is a value-result argument: the caller must initalize it
  to contain the size (in bytes) of the structure pointed to by addr; on return
  it will contain the actual size of the peer address.

  The returned address is truncated if the buffer provided is too small; in this
  case, addrlen will return a value greater than was supplied to the call.

  If no pending connections are present on the queue, and the socket is not
  marked as nonblocking, accept() blocks the caller until a connection is
  present. If the socket is marked nonblocking and no pending connections are
  present on the queue, accept() fails with the error EAGAIN or EWOULDBLOCK.

  In order to be notified of incoming connections on a socket, you can use
  select(2), poll(2) or epoll(2). A readable event will be delivered when a new
  connection is attempted and you may then call accept() to get a socket for
  that connection. Alternatively you can set the socket to deliver SIGIO when
  activity occurs on a socket; see socket(7) for details.

*/

int main()
{
  int server_fd = ::socket(AF_INET, SOCK_STREAM, 0);
  // error code test: server_fd = ::socket(999, SOCK_STREAM, 0);
  if (server_fd == -1)
  {
    // std::cerr is output stream for error messages, crucially unlike std::cout
    // it is unbuffered so don't have to wait for the buffer to flush to see in
    // terminal errno holds the error code of the most recently failed system
    // call or standard library function
    std::cerr << "socket() failed: " << std::strerror(errno) << '\n';
    return 1;
  }

  // Check that protocol is TCP
  int protocol = 0;
  socklen_t len =
      sizeof(protocol); // from man socklen_t: describes the length of a socket
                        // address. integer type of at least 32 bits.

  if (::getsockopt(server_fd, SOL_SOCKET, SO_PROTOCOL, &protocol, &len) == -1)
  {
    std::cerr << "getsockopt() failed: " << std::strerror(errno) << '\n';
    ::close(server_fd);
    return 1;
  }

  std::cout << "Assinged protocol number: " << protocol << '\n';
  std::cout << "IPPROTO_TCP value:        " << IPPROTO_TCP << '\n';

  if (protocol == IPPROTO_TCP)
  {
    std::cout << "Socket is using TCP!\n";
  }

  sockaddr_in address{};        // empty struct
  address.sin_family = AF_INET; // IPv4
  address.sin_port =
      htons(8080); // because we need to convert from litte endian on the
                   // machine to big endian for the internet
  address.sin_addr.s_addr =
      INADDR_ANY; // 0.0.0.0 so listen on every available network interface

  if (::bind(server_fd,
             reinterpret_cast<sockaddr *>(&address),
             sizeof(address)) == -1)
  {
    std::cerr << "bind() failed: " << std::strerror(errno) << '\n';
    ::close(server_fd);
    return 1;
  }

  // Run listen on socket to allow it to accept incoming connection requests
  // using accept
  int backlog_len = 10;
  if (::listen(server_fd, backlog_len) == -1)
  {
    std::cerr << "listen() failed: " << std::strerror(errno) << '\n';
    ::close(server_fd);
    return 1;
  }

  std::cout << "Server is listening on port 8080.\n";

  // we now need to use ::accept(), which will block execution until an incoming
  // connection arrives
  sockaddr_in
      client_addr{}; // when the server recieves a call the kernel will write
                     // clients IP to client_addr.sin_addr, ephemeral port
  // number to client_addr.sin_port and number of bytes to client_len in the
  // same way we did for ::bind()
  socklen_t client_len = sizeof(client_addr);

  int client_fd = ::accept(
      server_fd, reinterpret_cast<sockaddr *>(&client_addr), &client_len);
  if (client_fd == -1)
  {
    std::cerr << "accept() failed: " << std::strerror(errno) << '\n';
    ::close(server_fd);
    return 1;
  }

  std::cout << "Accepted a new connection! Client FD: " << client_fd << '\n';

  return 0;
}
