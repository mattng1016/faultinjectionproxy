#include <iostream>

#include "proxy.h"

int main (int argc, char *argv[]) {
  ProxyConfig config; 

  if (argc < 2) {
    std::cerr << "Usage: ./faultproxy --listen --upstream [--delay (ms)] [--rate (bytes/sec)] [--threshold (bytes)]";
    return 1;
  } 
  for (int i = 1; i < argc; i++) {
    std::string flag = argv[i];
    if (flag != "--listen" && flag != "--upstream" && flag != "--delay" && flag != "--rate" && flag != "--threshold") {
      std::cerr << "Unknonw option: " << flag << std::endl;
      return 1;
    }
    if (i + 1 >= argc) {
      std::cerr << "Missing flag value for " << flag << std::endl; 
      return 1;
    }
    std::string val = argv[++i];
    if (val.rfind("--", 0) == 0) {
      std::cerr << "Missing flag value for " << flag << std::endl; 
      return 1;
    }
    if (flag == "--listen") {
      config.listen = val;
    } else if (flag == "--upstream") {
      config.upstream = val;
    } else if (flag == "--delay") {
      config.delay = static_cast<u_int16_t>(stoi(val));
    } else if (flag == "--rate") {
      config.rate = static_cast<u_int16_t>(stoi(val));
    } else if (flag == "--threshold") {
      config.threshold = static_cast<u_int16_t>(stoi(val));
    }
  }
  proxy(config); 
  return 0;
}
