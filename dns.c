#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netdb.h>
#include <arpa/inet.h>

int main() {

    char hostname[] = "google.com";

    struct addrinfo hints;
    struct addrinfo *result;

    memset(&hints, 0, sizeof(hints));

    int status = getaddrinfo(hostname, NULL, &hints, &result);

    if (status != 0) {
        printf("DNS error: %s\n", gai_strerror(status));
        return 1;
    }

    printf("DNS resolution successful!\n");

    freeaddrinfo(result);

    return 0;
}
