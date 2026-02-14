#include <arpa/inet.h>
#include <netinet/in.h>
#include <pthread.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <unistd.h>

#define DOMAIN AF_INET // IPv4
#define COMMUNICATION_TYPE SOCK_DGRAM // UDP
#define PROTOCOL 0

#define MAX_CHAR_MSG 1024

void* waitMessage(void* arg) {
	const int clientfd = (int)(intptr_t)arg;
	char buff[MAX_CHAR_MSG] = {0};
	const char* left = "/q\n";
	while (1) {
		recv(clientfd, buff, MAX_CHAR_MSG - 1, 0);
		if (strcmp(buff, left) == 0) {
			printf("\x1b[31mleft the chat\x1b[0m\n");
		}
		else {
			printf("\x1b[34m%s\x1b[0m\n", buff);
		}
		memset(buff, 0, sizeof(buff));
	}
	return 0;
}

void* sendMessage(void* arg) {
	const int clientfd = (int)(intptr_t)arg;
	char buff[MAX_CHAR_MSG] = {0};
	const char* leave = "/q\n";
	while (strcmp(buff, leave) != 0) {
		memset(buff, 0, sizeof(buff));
		fgets(buff, sizeof(buff), stdin);
		send(clientfd, buff, strlen(buff), 0);
	}
	return 0;
}

int main(int argc, char* const argv[]) {
	if (argc < 3) {
		perror("ports missing. usage: <my_port> <peer_port>");
		return -1;
	}

	const int myPort = atoi(argv[1]);
	const int peerPort = atoi(argv[2]);

	const int clientfd = socket(DOMAIN, COMMUNICATION_TYPE, PROTOCOL);
	if (clientfd < 0) {
		perror("socket creation error");
		return  -1;
	}

	struct sockaddr_in myAddr;
	memset(&myAddr, 0, sizeof(myAddr));
	myAddr.sin_family = DOMAIN;
	myAddr.sin_port = htons(myPort);
	myAddr.sin_addr.s_addr = INADDR_ANY;

	if (bind(clientfd, (struct sockaddr*)&myAddr, sizeof(myAddr)) < 0) {
		perror("connection failed");
		return 0;
	}

	struct sockaddr_in peerAddr;
	memset(&peerAddr, 0, sizeof(peerAddr));
	peerAddr.sin_family = DOMAIN;
	peerAddr.sin_port = htons(peerPort);

	if (inet_pton(DOMAIN, "127.0.0.1", &peerAddr.sin_addr) <= 0) {
		perror("invalid address or address not suported");
		return -1;
	}

	if (connect(clientfd, (struct sockaddr*)&peerAddr, sizeof(peerAddr)) < 0) {
		perror("connection failed");
		return 0;
	}

	pthread_t recvThread, sendThread;
	pthread_create(&recvThread, NULL, waitMessage, (void*)(intptr_t)clientfd);
	pthread_create(&sendThread, NULL, sendMessage, (void*)(intptr_t)clientfd);

	pthread_join(sendThread, NULL);
	pthread_cancel(recvThread);
	pthread_join(recvThread, NULL);

	close(clientfd);
	return 0;
}
