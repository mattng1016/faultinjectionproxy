#include "proxy.h"
#include "socket.h"
#include <iostream>
#include <memory>
#include <netinet/in.h>
#include <sys/socket.h>

int splitAddr(std::string addr) {
  auto separator = addr.find(":");
  std::string address, port;
  if (separator != std::string::npos) {
    address = addr.substr(0, separator);
    port = addr.substr(separator+1); 
  }
  addr = address;
  return std::stoi(port);
}

bool startListen(const Socket& s, ProxyConfig& config) {
  int port = splitAddr(config.listen);
  sockaddr_in serverAddress{};
  serverAddress.sin_family = AF_INET;
  serverAddress.sin_port = htons(port);
  serverAddress.sin_addr.s_addr = INADDR_ANY;
  if (!bind(s.getFd(), (struct sockaddr*)&serverAddress, sizeof(serverAddress))) {
    std::cerr << "Binding error" << std::endl;
    return false;
  }
  if (!listen(s.getFd(), 5)) {
    std::cerr << "Listening error" << std::endl;
    return false;
  }
  return true;
}

bool connectUpstream(const Socket& s, ProxyConfig& config) {
  int port = splitAddr(config.upstream);
  sockaddr_in serverAddress{}; 
  serverAddress.sin_family = AF_INET;
  serverAddress.sin_port = htons(port);
  if (inet_pton(AF_INET, config.upstream.c_str(), &serverAddress.sin_addr) != 1) {
    std::cerr << "Upstream address error" << std::endl;
    return false;
  }
  if (!connect(s.getFd(), (struct sockaddr*)&serverAddress, sizeof(serverAddress))) {
    std::cerr << "Connection failure" << std::endl;
    return false;
  }
  return true;
}

void proxy(ProxyConfig &config) {
  Socket listenSocket {socket(AF_INET, SOCK_STREAM, 0)};
  Socket upstreamSocket {socket(AF_INET, SOCK_STREAM, 0)};
  if (!connectUpstream(upstreamSocket, config)) {
    return;
  }
  if (!startListen(listenSocket, config)) {
    return;
  }

  int fd = accept(listenSocket.getFd(), nullptr, nullptr);
  if (!fd) {
    std::cerr << "Accept failure" << std::endl;
    return;
  }
  Socket recvSocket {fd}; 



}



