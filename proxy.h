#include <iostream>

struct ProxyConfig {
  std::string listen;
  std::string upstream;
  u_int16_t delay;
};

void proxy(ProxyConfig&);
