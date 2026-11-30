# TCP Fault Injection Proxy

A small C++ TCP proxy for experimenting with slow connections and forced disconnects. It forwards raw bytes between one IPv4 client and an upstream server, with a forwarding thread in each direction.

## Build

From the project directory on macOS, use a compiler with C++20 support:

```sh
clang++ -std=c++20 -pthread main.cpp proxy.cpp socket.cpp -o faultproxy
```

## Try it locally

Open three terminals. Start the upstream server first, since the proxy connects to it before accepting a client.

1. **Upstream server**

   ```sh
   nc -l 127.0.0.1 9001
   ```

2. **Proxy**

   ```sh
   ./faultproxy --listen 127.0.0.1:9000 --upstream 127.0.0.1:9001 --delay 200
   ```

3. **Client**

   ```sh
   nc 127.0.0.1 9000
   ```

Type a line in either `nc` terminal and press Enter. It should appear in the other terminal. Try sending a longer line to see the proxy forward it in small chunks. The proxy handles one client per run. Use Ctrl+C to stop any processes still waiting when you finish.

## CLI options

| Option | Current behavior |
| --- | --- |
| `--listen <address:port>` | Sets the client-facing port. The current listener binds to all IPv4 interfaces regardless of the address supplied. |
| `--upstream <IPv4:port>` | Sets the upstream server. Use a numeric IPv4 address. |
| `--delay <ms>` | Adds a delay before forwarding each successful read in either direction. Defaults to `0`. |
| `--threshold <bytes>` | Shuts down both sockets when either direction's cumulative read count exceeds the threshold. The read that crosses it is discarded in full. Explicit values are currently stored as 16-bit unsigned integers. |
| `--rate <bytes/sec>` | Parsed by the CLI. Forwarding currently uses fixed pacing of about 100 bytes/sec per direction, in chunks of up to 10 bytes. |

## Implementation

`Socket` wraps a POSIX file descriptor and supports move semantics. Each forwarding thread reuses a read buffer and uses `std::span` to take byte ranges from it. The thread uses `std::chrono::steady_clock` and `sleep_until()` to pace writes across successive reads.

The project is intended for local experiments. TCP half-close propagation and comprehensive socket error handling are still open work.
