// c_port_scanner.c
// Simple port scanner using sockets in C.
// Scans ports 22, 80, 443, 3306 on localhost.

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

// scan_port() - tries to connect to a given IP and port
// Returns 1 if open, 0 if closed
int scan_port(const char *ip, int port) {
    int sock;
    struct sockaddr_in target;

    // Create a TCP socket
    sock = socket(AF_INET, SOCK_STREAM, 0);
    if (sock < 0) {
        return 0; // Could not create socket
    }

    // Set connection timeout using timeval
    struct timeval timeout;
    timeout.tv_sec = 1;   // 1 second timeout
    timeout.tv_usec = 0;
    setsockopt(sock, SOL_SOCKET, SO_SNDTIMEO, &timeout, sizeof(timeout));
    setsockopt(sock, SOL_SOCKET, SO_RCVTIMEO, &timeout, sizeof(timeout));

    // Set up the target address
    target.sin_family = AF_INET;
    target.sin_port = htons(port);
    target.sin_addr.s_addr = inet_addr(ip);

    // Try to connect
    int result = connect(sock, (struct sockaddr *)&target, sizeof(target));

    close(sock); // Always close the socket

    if (result == 0) {
        return 1; // Port is OPEN
    } else {
        return 0; // Port is CLOSED
    }
}

int main() {
    const char *target_ip = "127.0.0.1"; // Scan localhost
    int ports[] = {22, 80, 443, 3306};
    int num_ports = 4;

    printf("Scanning %s ...\n", target_ip);
    printf("----------------------------\n");

    for (int i = 0; i < num_ports; i++) {
        int port = ports[i];
        if (scan_port(target_ip, port)) {
            printf("Port %d: OPEN\n", port);
        } else {
            printf("Port %d: CLOSED\n", port);
        }
    }

    printf("----------------------------\n");
    printf("Scan complete.\n");

    return 0;
}
