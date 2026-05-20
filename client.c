#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <sys/socket.h>
#include "net_utils.h"

#define USAGE_STRING "serverAddress"
#define DESIRED_PORT 3500
#define BUFSIZE 50

int main(int argc, char** argv) {
    int exit_code = EXIT_FAILURE;
    // Argument Check
    if (argc != 2) {
        fprintf(stderr, "Usage: %s %s\n", argv[0], USAGE_STRING);
        return EXIT_FAILURE;
    }

    // Setup the Server Address 
    struct sockaddr_in serverAddr;
    memset(&serverAddr, 0, sizeof(serverAddr));
    serverAddr.sin_family = AF_INET;
    serverAddr.sin_port = htons(DESIRED_PORT);
    if (inet_pton(AF_INET, argv[1], &serverAddr.sin_addr) <= 0) {
        perror("Invalid server address");
        return EXIT_FAILURE;
    }


    // Setup our socket
    int clientSock = -1;
    clientSock = socket(AF_INET, SOCK_STREAM, IPPROTO_TCP);
    if (clientSock < 0) {
        perror("Socket creation failed");
        goto cleanup;
    }

    // Connect to the server
    if (connect(clientSock, (struct sockaddr *)&serverAddr, sizeof(serverAddr)) < 0) {
        perror("Connect failed");
        goto cleanup;
    }

    // Receive something from the server
    char recvBuf[BUFSIZE] = {0};
    uint32_t nlength, length;
    ssize_t status = recv_all(clientSock, (char*)&nlength, sizeof(nlength));
    if (status < 0) {
        perror("rcv failed");
        goto cleanup;
    } else if (status == 0) {
        printf("server disconnected properly\n");
        goto cleanup;
    }
    if ((length = ntohl(nlength)) >= BUFSIZE) {
        fprintf(stderr, "Security Alert: Payload too large. Dropping client.\n");
        goto cleanup;
    }

    status = recv_all(clientSock, recvBuf, length);
    if (status < 0) {
        perror("rcv failed");
        goto cleanup;
    } else if (status == 0) {
        printf("server disconnected properly\n");
        goto cleanup;
    }
    recvBuf[length] = 0; // ensures the buffer is printable
    printf("Received: \"%s\"\n", recvBuf);

    // Send something to the server
    uint32_t hostSend = 0;
    printf("0 - rock  |  1 - paper  |  2 - scissors\n");
    printf("Enter a number to send to the server: ");
    if (scanf("%u", &hostSend) != 1) {
        perror("Invalid input. Please enter a number.\n");
        goto cleanup;
    }

    uint32_t netSend = htonl(hostSend);
    status = send_all(clientSock, (char*)&netSend, sizeof(netSend));
    if (status < 0) {
        perror("Send failed");
        goto cleanup;
    } else if (status == 0) {
        printf("server disconnected properly\n");
        goto cleanup;
    }


    status = recv_all(clientSock, (char*)&nlength, sizeof(nlength));
    if (status < 0) {
        perror("Send failed");
        goto cleanup;
    } else if (status == 0) {
        printf("server disconnected properly\n");
        goto cleanup;
    }
    if ((length = ntohl(nlength)) >= BUFSIZE) {
        fprintf(stderr, "Security Alert: Payload too large. Dropping client.\n");
        goto cleanup;
    }
    status = recv_all(clientSock, recvBuf, length);
    if (status < 0) {
        perror("Send failed");
        goto cleanup;
    } else if (status == 0) {
        printf("server disconnected properly\n");
        goto cleanup;
    }
    
    recvBuf[length] = 0;
    printf("Received: \"%s\"\n", recvBuf);

    exit_code = EXIT_SUCCESS;

cleanup:
    if (clientSock != -1) {
        close(clientSock);
    }
    return exit_code;
}