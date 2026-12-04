#ifndef ROUTE_HANDLER_H
#define ROUTE_HANDLER_H

#include "req_handler.h"

// Value structure for the route hash table
typedef struct RouteEntry {
    const char* url;
    const char* method;
    ReqHandlerFun f;
} RouteEntry;

// Add a route to the route table that responds to GET requests on the given URL
bool addGetRoute(const char* url, ReqHandlerFun f);

// Add a route to the route table that responds to POST requests on the given URL
bool addPostRoute(const char* url, ReqHandlerFun f);

ReqHandler* routeHandler();

#endif
