CC ?= cc
CFLAGS ?= -O2 -Wall -Wextra -Werror -std=c99

echo_udp: examples/echo_udp.c udpsk.h
	$(CC) $(CFLAGS) -I. examples/echo_udp.c -o echo_udp -lpthread

clean:
	rm -f echo_udp
