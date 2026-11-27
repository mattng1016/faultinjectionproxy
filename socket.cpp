#include "socket.h"

Socket::Socket(int fd) {
  this->socketfd = fd;
}

Socket::~Socket() {
  close(this->socketfd);
}

int Socket::getFd() const {
  return this->socketfd;
}





