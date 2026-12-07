#define _POSIX_C_SOURCE 200809L
#define UDPSK_IMPLEMENTATION
#include "udpsk.h"

#include <signal.h>
#include <stdio.h>
#include <stdlib.h>

static volatile sig_atomic_t g_run = 1;
static void on_sig(int s) { (void)s; g_run = 0; }

static void on_dgram(udpsk_server_t *srv, const struct sockaddr_in *peer, socklen_t plen,
                     int slot, const uint8_t *data, int len, void *ud) {
    (void)slot; (void)ud;
    udpsk_sendto(srv, peer, plen, data, len);
}

int main(int argc, char **argv) {
    int port = argc > 1 ? atoi(argv[1]) : 8889;
    signal(SIGINT, on_sig);
    signal(SIGTERM, on_sig);

    udpsk_server_t srv;
    udpsk_config_t cfg = { .on_datagram = on_dgram, .reuse_addr = 1 };
    if (udpsk_start(&srv, port, &cfg) < 0) {
        fprintf(stderr, "Failed to bind UDP port %d\n", port);
        return 1;
    }
    printf("udpsk listening on :%d\n", port);
    while (g_run) udpsk_poll(&srv, 50);
    udpsk_stop(&srv);
    return 0;
}
