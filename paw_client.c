#include <stdio.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>

#define PORT 9000
#define TOTAL (1024 * 1024)

int main(int argc, char *argv[]) { 
	int sock;
	struct sockaddr_in addr;
	char buf[4096];
	int sent = 0;

	if (argc != 2) {
		printf("Usage: %s\n", argv[0]);
		return 1;
	}

	memset(buf, 'A', sizeof(buf));

	sock = socket(AF_INET, SOCK_STREAM, 0);

	addr.sin_family = AF_INET;
	addr.sin_port = htons(PORT);
	inet_pton(AF_INET, argv[1], &addr.sin_addr);

	connect(sock, (struct sockaddr *)&addr, sizeof(addr));

	while (sent < TOTAL) {
		int to_send = sizeof(buf);
		if (TOTAL - sent < to_send)
			to_send = TOTAL - sent;
		int n = write(sock, buf, to_send);
		if (n <= 0) break;
		sent += n;
	}

	printf( "Sent %d bytes\n", sent);

	close(sock);
	return 0;
}
