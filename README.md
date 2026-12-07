# udpsk — v0.1.0

Minimal, single-header C99 **UDP server & peer-slot dispatcher**.

## What This Is

`udpsk.h` is a single-header, zero-dependency C99 UDP server extracted from [`octetta/sk3`](https://github.com/octetta/sk3). It provides:
- Cross-platform POSIX + Winsock2 `select()` UDP receive loop (`udpsk_poll` or background-threaded `udpsk_start_async`)
- Knuth-hashed peer-slot indexing (`udpsk_peer_slot`) for stateful per-client UDP protocols without dynamic allocation
- `udpsk_sendto()` reply helper and `udpsk_send_once()` fire-and-forget sender

## Why I'd Use It

- **Eliminate UDP boilerplate**: No more copy-pasting `socket()` / `bind()` / `select()` / `recvfrom()` / Winsock startup across every small C daemon or synth emulator.
- **Zero dependencies**: Pure C99, single header (`#define UDPSK_IMPLEMENTATION`).
- **Stateful or stateless**: Use `peer_slot` to maintain per-client context (like `sk3`'s Forth contexts) or ignore it for stateless RPC/SRR datagrams.

## Where octetta Uses It

- **[`octetta/sk3`](https://github.com/octetta/sk3)** (`src/vendor/udpsk/`) — Powers `sk3`'s UDP Forth control server with per-peer `skode_t` contexts.
- **[`octetta/voder2k`](https://github.com/octetta/voder2k)** (`bridge/vendor/udpsk/`) — Drives `vt_emu.c`, the local C11 `vocaltract.h` + `miniaudio` SRR UDP server.
- **`octetta/srr-beam-p1`** — Fits `sid_emu.c` cleanly to replace manual UDP `poll`/`recvfrom` loops.

## Quick Example

```c
#define UDPSK_IMPLEMENTATION
#include "udpsk.h"

static void on_dgram(udpsk_server_t *srv, const struct sockaddr_in *peer, socklen_t plen,
                     int slot, const uint8_t *data, int len, void *ud) {
    (void)slot; (void)ud;
    udpsk_sendto(srv, peer, plen, data, len); /* echo datagram */
}

int main(void) {
    udpsk_server_t srv;
    udpsk_config_t cfg = { .on_datagram = on_dgram, .reuse_addr = 1 };
    if (udpsk_start(&srv, 8889, &cfg) < 0) return 1;
    while (1) udpsk_poll(&srv, 50);
    return 0;
}
```

## Build & Run Example

```sh
make
./echo_udp 8889
```

## License

[MIT License](LICENSE)
