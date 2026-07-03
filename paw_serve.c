#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <arpa/inet.h>

#define PORT 9000
#define TOTAL (1024 * 1024)

int main(void) {
	int server_fd, client_fd;
	struct sockaddr_in addr;
	char buf[4096];
	int receiver = 0;

	server_fd = socket(AF_INET, SOCK_STREAM, 0);

	addr.sin_family = AF_INET;
	addr.sin_addr.s_addr = INADDR_ANY;
	addr.sin_port = htons(PORT);

	bind(server_fd, (struct sockaddr *)&addr, sizeof(addr));
	listen(server_fd, 1);

	printf("Waiting for connection...\n");
	client_fd = accept(server_fd, NULL, NULL);

	while (receiver < TOTAL) {
		int n = read(client_fd, buf, sizeof(buf));
		if (n <= 0) break;
		receiver += n; 
	}

	printf("Received %d bytes\n", receiver);

	close(client_fd);
	close(server_fd);
	return 0;
}
