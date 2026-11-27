#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <unistd.h>

class Socket {
public:
  Socket(int fd);
  ~Socket();
  int getFd() const;
private:
  int socketfd;
};
