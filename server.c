#include <asm-generic/socket.h>
#include <sys/socket.h>
#include <stdio.h> 
#include <string.h>
#include <netinet/in.h>
#include <unistd.h>
#include <stdbool.h>

int handle_client(int client_socket) {
    ssize_t n = 0;
    char buf[1024];
    const char* hello = "http/1.1 200 OK\r\n\r\n<H1>Hello, world</H1>";

    printf("\n---\n");
    for(;;) { 
        memset(buf,0,sizeof(buf));  

        n = read(client_socket, buf, sizeof(buf)-1); 
        if (n < 0) {
            perror("read()");
            return -1;
        }
        if (n == 0) { 
            printf("connection closed gracefully\n");
            return 0;
        }
        printf("%s", buf);
        (void)write(client_socket, hello, strlen(hello));
        close(client_socket);
        break;
    }
    printf("\n---\n");
    return 0;
}

int main() {
    /* c89 standard */
    /* declarations */
    struct sockaddr_in bind_addr;
    int rc = 0;
    int tcp_socket = 0;
    int ret = 0;
    int client_socket = 0;
    int enabled = true; 

    /* initalize */
    tcp_socket = socket(AF_INET, SOCK_STREAM, 0); 
    if (tcp_socket < 0) {
        perror("socket()");
        return 1;
    }
    printf("socket creation succeeded\n");
    setsockopt(tcp_socket, SOL_SOCKET, SO_REUSEADDR, &enabled, sizeof(enabled));

    /* we use sockaddr_in struct type from the <arpa/inet.h> 
    instead of sockaddr struct because it address information is more defined and easier to work with */

    memset(&bind_addr, 0, sizeof(bind_addr));
    bind_addr.sin_port = htons(6969);
    bind_addr.sin_family = AF_INET;    
    bind_addr.sin_addr.s_addr = INADDR_ANY; 
    /*bind takes in the socket, a sockaddr struct pointer and the length of the struct
    the struct type we used was "sockaddr_in" so we are forced to cast it to a sockaddr pointer to pass it through the bind function */

    rc = bind(tcp_socket, (const struct sockaddr*)&bind_addr, sizeof(bind_addr));
    if (rc < 0) {
        perror("bind()");
        ret = 1;
        goto exit;
    }
    printf("bind succeeded\n");
    
    rc = listen(tcp_socket, SOMAXCONN);
    if (rc < 0) {
        perror("listen()");
        ret = 1;
        goto exit;
    }
    printf("listen succeeded\n");

    for(;;) {
        printf("waiting for a connection..."); 
        client_socket = accept(tcp_socket, NULL, NULL); 
        printf("got a connection\n");
        rc = handle_client(client_socket);
        /* ignore errors cause we dont care for now */
    }
exit:
    close(tcp_socket);

    return ret;
}
