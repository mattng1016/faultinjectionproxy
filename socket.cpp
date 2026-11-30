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

Socket::Socket(Socket&& s) noexcept :socketfd(s.socketfd) {
  s.socketfd = -1;
}

Socket& Socket::operator=(Socket&& s) noexcept {
  if (this == &s) {
    return *this;
  }
  if (this->socketfd == -1) {
    ::close(this->socketfd);
  }
  this->socketfd = s.socketfd;
  s.socketfd = -1;
  return *this;
}





