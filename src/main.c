#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <signal.h>

int setup_server(int port) {
    
    int server_fd;
    struct sockaddr_in address;
    
    //Create the Socket File Descriptor and check if it returns -1(=failure)
    if((server_fd = socket(AF_INET, SOCK_STREAM, 0)) < 0) {
        perror("socket failed");
        exit(EXIT_FAILURE);
    }
    
    // Forcefully attaching socket to the port 8080
    int opt = 1;
    if (setsockopt(server_fd, SOL_SOCKET, SO_REUSEADDR, &opt, sizeof(opt))) {
        perror("setsockopt");
        exit(EXIT_FAILURE);
    }

    //Adress definition
    address.sin_family = AF_INET;
    address.sin_addr.s_addr = INADDR_ANY; //Listen on 0.0.0.0
    address.sin_port = htons(port); // Port 8080

    //Bind the socket to the address and check if the generic pointer we asked worked 
    if(bind(server_fd,(struct sockaddr *)& address, sizeof(address)) < 0) {
        perror("bind failed");
        exit(EXIT_FAILURE);
    }
    
    //listen to the current socket
    if(listen(server_fd, 1) != 0) {
        perror("listening failed");
        exit(EXIT_FAILURE);
    }
    return server_fd;
}


int main() {
    signal(SIGPIPE,SIG_IGN);

    int server_fd;
    server_fd = setup_server(8080);

    struct sockaddr_in address;
    while(1) {
        printf("\nWaiting for a connection...\n");

        // accept() overwrites addrlen, so reset it for every connection
        socklen_t addrlen = sizeof(address);
        int new_socket = accept(server_fd, (struct sockaddr *)&address, &addrlen); 
        if(new_socket == -1) {
            fprintf(stderr,"sokcet error\n");
            continue;
        }
        
        //Read the data from the socket
        char buffer[1024] = {0};
        const int num_bytes_read = read(new_socket, buffer, sizeof(buffer) - 1);
        if (num_bytes_read == 0 || num_bytes_read == -1)
        {
            fprintf(stderr, "didnt read bytes\n");
            close(new_socket);
            continue;
        }
        

        if(strncmp(buffer,"GET / ", 6) == 0){
            
            FILE * index = fopen("index.html","r");
            if(index == NULL) {
                perror("allocation failed");
                char *error = "HTTP/1.1 500 Internal Server Error\r\nPage not found Internal Server Error!";
                write(new_socket, error, strlen(error));
                close(new_socket);
                continue;
            }
                
            fseek(index, 0, SEEK_END);
            long length = ftell(index);
            rewind(index);

            char *file_data = malloc(length * sizeof(char));
            if (file_data) { 
                fread(file_data, 1, length, index);

                char *header = "HTTP/1.1 200 OK\nContent-Type: text/html\n\n";
                write(new_socket, header, strlen(header));
                write(new_socket, file_data, length);

                free(file_data); 
            }
            fclose(index);
        }else if(strncmp(buffer,"GET /image.png ",15) == 0 || strncmp(buffer,"GET /image ",11) == 0) {
            FILE * index = fopen("image.png","rb");
            if(index == NULL) {
                perror("fetching the image failed");
                char *error = "HTTP/1.1 500 Internal Server Error\r\nPage not found Internal Server Error!";
                write(new_socket, error, strlen(error));
                close(new_socket);
                continue;
            }
                
            fseek(index, 0, SEEK_END);
            long length = ftell(index);
            rewind(index);

            char *file_data = malloc(length * sizeof(char));

            if (file_data) {
                fread(file_data, 1, length, index);

                char *header = "HTTP/1.1 200 OK\nContent-Type: image/png\n\n";
                write(new_socket, header, strlen(header));
                write(new_socket, file_data, length);

                free(file_data);
            }
            fclose(index);
        }else {
            char *error = "HTTP/1.1 404 Not Found\n\nPage not found!";
            write(new_socket, error, strlen(error));
        }
        
        // print what we received
        printf("Received Request:\n%s\n", buffer);

        close(new_socket);
    }
    return 0;
}
