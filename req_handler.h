#ifndef REQ_HANDLER_H
#define REQ_HANDLER_H

#include <stdbool.h>

#include "http_prot.h"
#include "hash_table.h"

typedef enum HandlerResult {
    REQ_CONTINUE,
    REQ_STOP,
    REQ_RESTART
} HandlerResult;

// function signature for the request handlers
typedef HandlerResult (*ReqHandlerFun)(HttpRequest*, HttpResponse*, HashTable*);

// Node structure for request handler chain
typedef struct ReqHandler {
    ReqHandlerFun func;
    struct ReqHandler* next;
    char* name;
} ReqHandler;

// Adds a new ReqHandler to the beginning of the linked list
void prependReqHandler(ReqHandler*);

// Adds a new ReqHandler to the end of the linked list
void appendReqHandler(ReqHandler*);

// Inserts a new ReqHandler AFTER an existing ReqHandler in the linked list with a name that matches the given string
// Returns true if successful, false if the given name does not match an existing ReqHandler
bool insertReqHandler(char*, ReqHandler*);

// Allocates a new ReqHandler and initializes its name and function
ReqHandler* newReqHandler(char*, ReqHandlerFun);

// Creates a linked list of ReqHandlers
// Returns true if successful, false if the linked list could not be created
// Note: this must be called before ReqHandlers can be added to the list
bool initReqHandlers();

// Processes the given HTTP request by passing it along to each request handler in the chain.
// Returns the final HTTP response to be sent to the client.
HttpResponse* processRequest(HttpRequest* req);

#endif
