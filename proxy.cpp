#include "proxy.h"
#include "socket.h"
#include <cstdio>
#include <iostream>
#include <netinet/in.h>
#include <sys/socket.h>

//Splits address and returns port
int splitAddr(std::string &addr) {
  auto separator = addr.find(":");
  std::string address, port;
  if (separator != std::string::npos) {
    address = addr.substr(0, separator);
    port = addr.substr(separator+1); 
  } else {
    return -1;
  }
  addr = address;

  return stoi(port);
}

//Starts listening to the given socket
bool startListen(const Socket& s, ProxyConfig& config) {
  int port = splitAddr(config.listen);
  if (port == -1) {
    std::cerr << "Expected address:port\n";
    return false;
  }
  sockaddr_in serverAddress{};
  serverAddress.sin_family = AF_INET;
  serverAddress.sin_port = htons(port);
  serverAddress.sin_addr.s_addr = INADDR_ANY;
  if (bind(s.getFd(), (struct sockaddr*)&serverAddress, sizeof(serverAddress)) == -1) {
    std::cerr << "Binding error\n";
    return false;
  }
  if (listen(s.getFd(), 5) == -1) {
    std::cerr << "Listening error\n";
    return false;
  }
  std::cout << "Listening to: " << config.listen << "\n";
  return true;
}

//Conencts socket to given address
bool connectUpstream(const Socket& s, ProxyConfig& config) {
  int port = splitAddr(config.upstream);
  if (port == -1) {
    std::cerr << "Expected address:port\n";
    return false;
  }
  sockaddr_in serverAddress{}; 
  serverAddress.sin_family = AF_INET;
  serverAddress.sin_port = htons(port);
  if (inet_pton(AF_INET, config.upstream.c_str(), &serverAddress.sin_addr) != 1) {
    std::cerr << "Upstream address error" << "\n";
    return false;
  }
  if (connect(s.getFd(), reinterpret_cast<sockaddr*>(&serverAddress), sizeof(serverAddress)) == -1) {
    std::perror("connect");
    return false;
  }
  std::cout << "Connected to: " << config.upstream << "\n";
  return true;
}

Socket proxyInit(ProxyConfig &config, Socket &upstreamSocket) {
  Socket listenSocket {socket(AF_INET, SOCK_STREAM, 0)};
  if (!connectUpstream(upstreamSocket, config)) {
    return NULL;
  }
  if (!startListen(listenSocket, config)) {
    return NULL;
  }
  std::cout << "1teset";
  int fd = accept(listenSocket.getFd(), nullptr, nullptr);
  std::cout << "teset";
  if (!fd) {
    std::cerr << "Accept failure" << std::endl;
    return NULL;
  } else std::cout << "Receiving from: " << config.listen << "\n";
  std::cout << "test";
  Socket recvSocket {fd}; 
  return recvSocket;
}

void proxy(ProxyConfig& config) {
  Socket upstreamSocket {socket(AF_INET, SOCK_STREAM, 0)}; 
  Socket recvSocket = proxyInit(config, upstreamSocket);
  char buffer[1024] = {0};

  while (true) {
    recv(recvSocket.getFd(), buffer, sizeof(buffer), 0); 
    std::cout << buffer << "\n";
    send(upstreamSocket.getFd(), buffer, sizeof(buffer), 0);
  } 
}



