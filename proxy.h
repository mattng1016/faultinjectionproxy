#include <cstdint>
#include <iostream>

struct ProxyConfig {
  std::string listen;
  std::string upstream;
  u_int16_t delay = 0;
  u_int16_t rate = 500;
  u_int32_t threshold = UINT32_MAX;
};

void proxy(ProxyConfig&);
