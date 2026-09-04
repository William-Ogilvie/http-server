#include <iostream>
#include <sys/socket.h> // socket(), bind(), listen(), setsockopt()

/*
  From man 2 socket
  // Domain arugment is communication domain which is the protcol family for
  communication, we are going to use IPv4
  // AF_INET: IPv4 Internet protocols
  // Socket comes with a type which specifies communication semantics, we are
  going to use SOCK_STEAM
  // SOCK_STREAM: two-way, connection based byte stream
  // Socket also has a protocol argument which i sjust the protcol to use with
  the socket, generally you can just use 0 which is the default
  // as most of the time there is only one protocol to actually use. In our case
  this should be TCP which we will check
*/

int main() {
  int server_fd = ::socket(
      AF_INET, SOCK_STREAM,
      0); // use server_fd to avoid calling it socket, fd for file descriptor
  // AF_INET means IPv4 and SOCK_STREAM means we are doing byte-stream socket,
  // protocol 0 is the default which will be TCP
  std::cout << "Hello HTTP_SERVER!" << std::endl;
  return 0;
}
