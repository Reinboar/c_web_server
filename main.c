#include <sys/socket.h>
#include <arpa/inet.h>
#include <netinet/in.h>
#include <sys/types.h>
#include <unistd.h>
#include <stdlib.h>
#include <stdio.h>

#include "http_prot.h"
#include "req_handler.h"
#include "string_util.h"

// Request Handlers
#include "static_handler.h"
#include "template_parser.h"
#include "access_handler.h"
#include "route_handler.h"

#define LISTEN_PORT 8080
#define CLIENT_BUFFER_SIZE 1024*1024*2 // 2MB per client buffer

// Creates a descriptor for use as the server's listening socket
int createListenSocket() {
    struct sockaddr_in sa;
    sa.sin_family = AF_INET;
    sa.sin_addr.s_addr = INADDR_ANY;
    sa.sin_port = htons(LISTEN_PORT);
    int serverFd = socket(AF_INET, SOCK_STREAM, 0);

    int activate = 1;
    setsockopt(serverFd, SOL_SOCKET, SO_REUSEADDR, &activate, sizeof(activate));

    if (bind(serverFd, (void*)&sa, sizeof(sa)) != 0) {
        printf("Error while binding socket.\n");
        exit(-1);
    }

    return serverFd;
}

// Blocks execution until a client has connected to the server's listening port
// Returns the descriptor for the socket that the client is connected to
int acceptClientConnection(int serverFd, struct sockaddr_in* ca) {
    unsigned int address_size;
    return accept(serverFd,(void*)ca, &address_size);
}

// Initiates parsing the HTTP input from the client and building and sending a response
// Returns 0 on success, any other value for failure.
int clientSocketProcess(int clientFd, char* ip) {
    char* buffer = calloc(1, CLIENT_BUFFER_SIZE); // input buffer
    int inSize; // size of the received message

    int actualSize = recv(clientFd, buffer, CLIENT_BUFFER_SIZE-1, 0); 
    if (actualSize >= CLIENT_BUFFER_SIZE) {
        printf("Request was longer than the permitted size of %dMB.\n", CLIENT_BUFFER_SIZE/(1024*1024));
        return 0; // kill current process
    }
    HttpRequest* req = readHttpReq(&buffer);
    req->ip = ip;
    printf("Request parsed\n");
    HttpResponse* resp = processRequest(req);
    printf("Request processed\n");
    char* rawResp = compileHttpResp(resp);
    printf("Response compiled\n");
    // printf("Response: %s\n", rawResp);
    send(clientFd, rawResp, resp->binaryBodySize, 0);
    printf("Response sent\n");
    close(clientFd);
    destroyHttpReq(req);
    destroyHttpResp(resp);
    free(rawResp);
    return 0;
}

// Redirects requests for "/" to "/index.html"
HandlerResult homeRedirect(HttpRequest* req, HttpResponse* resp, HashTable* ht) {
    req->url = copyString("/index.html");
    return REQ_RESTART;
}


// Allocates and initializes the request handlers for this server
// Routes for the route request handler are also initialized
void setupHandlers() {
    appendReqHandler(accessHandler());
    appendReqHandler(routeHandler());
    appendReqHandler(staticFileHandler());
    appendReqHandler(templateHandler());

    addGetRoute("/", homeRedirect);
}

int main() {
    pid_t child_pid;

    int serverFd = createListenSocket();

    initReqHandlers();
    setupHandlers();

    // Listen for incoming connections
    if (listen(serverFd, 100)!=0) {
        printf("Error occurred while attempting to listen on socket.\n");
        exit(-1);
    }

    printf("Listening...\n");

    while(1) {
        // Accept an incoming connection
        struct sockaddr_in ca;
        int clientFd = acceptClientConnection(serverFd, &ca);

        // If error occurred while creating client socket, error out of the program
        if (clientFd < 0) {
            printf("Could not create client socket.\n");
            exit(-1);
        }
        
        // Display the client connection information
        printf("<- %s:%d\n", inet_ntoa(ca.sin_addr), ntohs(ca.sin_port));

        // Fork a process to handle data from the client connection
        child_pid = fork();

        // Process client socket if this is the child process, continue to listen for connections otherwise
        if (child_pid == 0) {
            clientSocketProcess(clientFd, copyString(inet_ntoa(ca.sin_addr)));
            return 0;
        }
    }

}
