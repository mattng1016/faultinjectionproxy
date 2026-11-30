#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <unistd.h>
#include <utility>

class Socket {
public:
  Socket(int fd);
  ~Socket();
  int getFd() const;
  Socket(const Socket& s) = delete;
  Socket& operator=(const Socket& s) = delete;
  Socket(Socket&& s) noexcept;
  Socket& operator=(Socket&& s) noexcept;
private:
  int socketfd;
};
