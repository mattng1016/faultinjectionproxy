#include "proxy.h"
#include "socket.h"

#include <cerrno>
#include <chrono>
#include <algorithm>
#include <cstdio>
#include <iostream>
#include <netinet/in.h>
#include <span>
#include <sys/socket.h>
#include <thread>

// Splits address and returns port
int splitAddr(std::string &addr) {
  auto separator = addr.find(":");
  std::string address, port;
  if (separator != std::string::npos) {
    address = addr.substr(0, separator);
    port = addr.substr(separator + 1);
  } else {
    return -1;
  }
  addr = address;

  return stoi(port);
}

// Starts listening to the given socket
bool startListen(const Socket &s, ProxyConfig &config) {
  int port = splitAddr(config.listen);
  if (port == -1) {
    std::cerr << "Expected address:port\n";
    return false;
  }
  sockaddr_in serverAddress{};
  serverAddress.sin_family = AF_INET;
  serverAddress.sin_port = htons(port);
  serverAddress.sin_addr.s_addr = INADDR_ANY;
  if (bind(s.getFd(), (struct sockaddr *)&serverAddress,
           sizeof(serverAddress)) == -1) {
    std::cerr << "Binding error\n";
    return false;
  }
  if (listen(s.getFd(), 5) == -1) {
    std::cerr << "Listening error\n";
    return false;
  }
  std::cout << "Listening to: " << config.listen << ":" << port << "\n";
  return true;
}

// Conencts socket to given address
bool connectUpstream(const Socket &s, ProxyConfig &config) {
  int port = splitAddr(config.upstream);
  if (port == -1) {
    std::cerr << "Expected address:port\n";
    return false;
  }
  sockaddr_in serverAddress{};
  serverAddress.sin_family = AF_INET;
  serverAddress.sin_port = htons(port);
  if (inet_pton(AF_INET, config.upstream.c_str(), &serverAddress.sin_addr) !=
      1) {
    std::cerr << "Upstream address error" << "\n";
    return false;
  }
  if (connect(s.getFd(), reinterpret_cast<sockaddr *>(&serverAddress),
              sizeof(serverAddress)) == -1) {
    std::perror("connect");
    return false;
  }
  std::cout << "Connected to: " << config.upstream << ":" << port << "\n";
  return true;
}

Socket proxyInit(ProxyConfig &config, Socket &upstreamSocket) {
  Socket listenSocket{socket(AF_INET, SOCK_STREAM, 0)};
  if (!connectUpstream(upstreamSocket, config)) {
    return NULL;
  }
  if (!startListen(listenSocket, config)) {
    return NULL;
  }
  int fd = accept(listenSocket.getFd(), nullptr, nullptr);
  if (fd == -1) {
    std::cerr << "Accept failure" << std::endl;
    return NULL;
  }
  std::cout << "Client connected" << "\n";
  Socket recvSocket{fd};
  return recvSocket;
}

void sendAll(Socket &dest, std::span<const char> s, std::size_t size) {
  std::size_t sent = 0;
  auto real = s.first(size);
  while (true) {
    auto n = send(dest.getFd(), real.data(), real.size(), 0);
    sent += n;
    if (sent == size) {
      break;
    }
    real = real.subspan(n);
  }
}

void recvAndSend(Socket &recvSoc, Socket &sendSoc, const ProxyConfig &config) {
  std::array<char, 4096> buffer;
  u_int32_t byteSent = 0;
  auto nextSend = std::chrono::steady_clock::now();
  while (true) {
    auto recvNum = recv(recvSoc.getFd(), buffer.data(), buffer.size(), 0);
    byteSent += recvNum;
    if (byteSent > config.threshold) {
      shutdown(recvSoc.getFd(), SHUT_RDWR);
      shutdown(sendSoc.getFd(), SHUT_RDWR);
      break;
    }
    if (recvNum == 0) {
      break;
    }
    if (recvNum == -1) {
      if (errno == EINTR) {
        continue;
      }
      std::perror("recv");
      break;
    }
    auto pending = std::span<const char>{buffer}.first(recvNum);
    std::this_thread::sleep_for(std::chrono::milliseconds(config.delay));
    while (!pending.empty()) {
      int count = std::min(pending.size(), std::size_t{10});
      std::this_thread::sleep_until(nextSend);
      sendAll(sendSoc, pending.first(count), count);
      pending = pending.subspan(count);
      nextSend = std::chrono::steady_clock::now() + std::chrono::milliseconds(10 * count);
    }
  }
}

void proxy(ProxyConfig &config) {
  Socket upstream{socket(AF_INET, SOCK_STREAM, 0)};
  Socket client = proxyInit(config, upstream);

  std::thread t1([&] { recvAndSend(client, upstream, config); });
  std::thread t2([&] { recvAndSend(upstream, client, config); });

  t1.join();
  t2.join();
}
