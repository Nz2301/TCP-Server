#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define PORT 8080
#define BUFFER_SIZE 1024

int main()
{
    int server_fd, new_socket;
    struct sockaddr_in address;
    int opt = 1;
    int addrlen = sizeof(address);
    char buffer[BUFFER_SIZE] = {0};
    char *hello = "Hello Client from server";

    // 1. Create socket file descriptor
    if ((server_fd = socket(AF_INET, SOCK_STREAM, 0)) == -1)
    {
        perror("socket failed");
        exit(EXIT_FAILURE);
    }

    // Optional: Helps in reuse of address. Prevents "address already in use" error.
    // SO_REUSEPORT was removed as it caused "Protocol not available" error on some systems.
    if (setsockopt(server_fd, SOL_SOCKET, SO_REUSEADDR, &opt, sizeof(opt)))
    {
        perror("setsockopt failed");
        exit(EXIT_FAILURE);
    }

    // 2. Configure server address
    address.sin_family = AF_INET;
    address.sin_addr.s_addr = INADDR_ANY; // Listen on all available interfaces (0.0.0.0)
    address.sin_port = htons(PORT);       // Convert port to network byte order (Host TO Network Short)

    // 3. Bind the socket to the specified IP and port
    if (bind(server_fd, (struct sockaddr *)&address, sizeof(address)) < 0)
    {
        perror("bind failed");
        exit(EXIT_FAILURE);
    }

    // 4. Listen for incoming connections (max 3 pending connections in queue)
    if (listen(server_fd, 3) < 0)
    {
        perror("listen failed");
        exit(EXIT_FAILURE);
    }
    printf("Server listening on port %d...\n", PORT);

    // 5. Accept an incoming connection
    // This call blocks until a client connects
    if ((new_socket = accept(server_fd, (struct sockaddr *)&address, (socklen_t *)&addrlen)) < 0)
    {
        perror("accept failed");
        exit(EXIT_FAILURE);
    }
    printf("Client connected: %s\n", inet_ntoa(address.sin_addr));

    // 6. Send/receive data
    read(new_socket, buffer, BUFFER_SIZE); // Read data from client
    printf("Client message: %s\n", buffer);

    send(new_socket, hello, strlen(hello), 0); // Send data to client
    printf("Hello message sent to client\n");

    // 7. Close the client connection and the server socket
    close(new_socket);
    close(server_fd);

    return 0;
}
