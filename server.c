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
#define BACKLOG 1

int main(int argc, char** argv) {
    int exit_code = EXIT_FAILURE;
    // Argument Check
    if (argc != 2) {
        fprintf(stderr, "Usage: %s %s\n", argv[0], USAGE_STRING);
        return EXIT_FAILURE;
    }

    // Setup the address we'll bind to
    struct sockaddr_in serverAddr;
    memset(&serverAddr, 0, sizeof(serverAddr)); // Zero out the memory
    serverAddr.sin_family = AF_INET;
    serverAddr.sin_port = htons(DESIRED_PORT);
    
    // Convert IP string to binary network format
    if (inet_pton(AF_INET, argv[1], &serverAddr.sin_addr) <= 0) {
        perror("Invalid server address");
        return EXIT_FAILURE;
    }

    // Setup our socket

    int serverSock = -1;
    int client1Sock = -1;
    int client2Sock = -1;
    serverSock = socket(AF_INET, SOCK_STREAM, IPPROTO_TCP);
    if (serverSock < 0) {
        perror("Socket creation failed");
        goto cleanup;
    }

    // Bind our socket to our address
    if (bind(serverSock, (struct sockaddr *)&serverAddr, sizeof(serverAddr)) < 0) {
        perror("Bind failed");
        goto cleanup;
    }

    // Listen for incoming connections
    if (listen(serverSock, BACKLOG) < 0) {
        perror("Listen failed");
        goto cleanup;
    }

    // Accept a connection
    struct sockaddr_in client1Addr;
    memset(&client1Addr, 0, sizeof(client1Addr));
    socklen_t client1AddrLen = sizeof(client1Addr);
    
    client1Sock = accept(serverSock, (struct sockaddr *)&client1Addr, &client1AddrLen);
    if (client1Sock < 0) {
        perror("Accept failed");
        goto cleanup;
    }
    printf("Accepted client1: %s\n", inet_ntoa(client1Addr.sin_addr));

    struct sockaddr_in client2Addr;
    memset(&client2Addr, 0, sizeof(client2Addr));
    socklen_t client2AddrLen = sizeof(client2Addr);
    
    client2Sock = accept(serverSock, (struct sockaddr *)&client2Addr, &client2AddrLen);
    if (client2Sock < 0) {
        perror("Accept failed");
        goto cleanup;
    }
    printf("Accepted client2: %s\n", inet_ntoa(client2Addr.sin_addr));

    // Send something to the client
    char sendBuf[BUFSIZE] = {0};
    snprintf(sendBuf, BUFSIZE, "Welcome to RPS!");
    uint32_t length = strlen(sendBuf);
    uint32_t nlength = htonl(length);
    ssize_t status = send_all(client1Sock, (char*)&nlength, sizeof(nlength));
    if (status < 0) {
        perror("Send failed");
        goto cleanup;
    } else if (status == 0) {
        printf("client1 disconnected properly\n");
        goto cleanup;
    }
    status = send_all(client1Sock, sendBuf, length);
    if (status < 0) {
        perror("Send failed");
        goto cleanup;
    } else if (status == 0) {
        printf("client1 disconnected properly\n");
        goto cleanup;
    }

    status = send_all(client2Sock, (char*)&nlength, sizeof(nlength));
    if (status < 0) {
        perror("Send failed");
        goto cleanup;
    } else if (status == 0) {
        printf("client2 disconnected properly\n");
        goto cleanup;
    }
    status = send_all(client2Sock, sendBuf, length);
    if (status < 0) {
        perror("Send failed");
        goto cleanup;
    } else if (status == 0) {
        printf("client2 disconnected properly\n");
        goto cleanup;
    }

    printf("sent hello... game start...\n");

    // Receive the client's message
    uint32_t netRcv1 = -1;
    uint32_t hostRcv1 = -1;
    length = sizeof(netRcv1);
    status = recv_all(client1Sock, (char*)&netRcv1, length);
    hostRcv1 = ntohl(netRcv1);
    if (status < 0) {
        perror("Send failed");
        goto cleanup;
    } else if (status == 0) {
        printf("client1 disconnected properly\n");
        goto cleanup;
    }
    printf("Received: \"%u\"\n", hostRcv1);

    uint32_t netRcv2 = -1;
    uint32_t hostRcv2 = -1;
    length = sizeof(netRcv2);
    status = recv_all(client2Sock, (char*)&netRcv2, length);
    hostRcv2 = ntohl(netRcv2);
    if (status < 0) {
        perror("Send failed");
        goto cleanup;
    } else if (status == 0) {
        printf("client2 disconnected properly\n");
        goto cleanup;
    }
    printf("Received: \"%u\"\n", hostRcv2);


    // 0 - rock // 1 - paper  // 2 - scissors
    int winnerSock, loserSock;
    char FirstSendBuf[BUFSIZE] = {0};
    char SecondSendBuf[BUFSIZE] = {0};

    if (hostRcv1 == hostRcv2) {
        printf("draw\n");
        winnerSock = client2Sock;
        loserSock = client1Sock;
        snprintf(FirstSendBuf, BUFSIZE, "draw");
        snprintf(SecondSendBuf, BUFSIZE, "draw");
    } else {
        if (hostRcv2 == (hostRcv1 + 1) % 3) {
            // hostRcv2 is the winning pick
            // client2 wins
            winnerSock = client2Sock;
            loserSock = client1Sock;
            printf("client 2 wins\n");
        } else {
            loserSock = client2Sock;
            winnerSock = client1Sock;
            printf("client 1 wins\n");
        }

        snprintf(FirstSendBuf, BUFSIZE, "You are the winner");
        snprintf(SecondSendBuf, BUFSIZE, "You are the loser");        
    }

    length = strlen(FirstSendBuf);
    nlength = htonl(length);
    status = send_all(winnerSock, (char*)&nlength, sizeof(nlength));
    if (status < 0) {
        perror("Send failed");
        goto cleanup;
    } else if (status == 0) {
        printf("client disconnected properly\n");
        goto cleanup;
    }
    status = send_all(winnerSock, FirstSendBuf, length);
    if (status < 0) {
        perror("Send failed");
        goto cleanup;
    } else if (status == 0) {
        printf("client disconnected properly\n");
        goto cleanup;
    }


    length = strlen(SecondSendBuf);
    nlength = htonl(length);
    status = send_all(loserSock, (char*)&nlength, sizeof(nlength));
    if (status < 0) {
        perror("Send failed");
        goto cleanup;
    } else if (status == 0) {
        printf("client disconnected properly\n");
        goto cleanup;
    }
    status = send_all(loserSock, SecondSendBuf, length);
    if (status < 0) {
        perror("Send failed");
        goto cleanup;
    } else if (status == 0) {
        printf("client disconnected properly\n");
        goto cleanup;
    }

    printf("results sent\n");
    exit_code = EXIT_SUCCESS;

cleanup:
    // Cleanup and exit
    if (client1Sock != -1) {
        close(client1Sock);
    }
    if (client2Sock != -1) {
        close(client2Sock);
    }
    if (serverSock != -1) {
        close(serverSock);
    }
    return exit_code;
}