#include <stdlib.h>
#include <stdio.h>
#include <string.h>

#include "http_prot.h"
#include "string_util.h"

#define RAW_RESPONSE_MAX_SIZE 4*1024*1024 // 4 Megabytes

HttpResponse* newHttpResp() {
    HttpResponse* resp = calloc(1, sizeof(HttpResponse));
    resp->binaryBodySize = -1;
    return resp;
}

bool destroyHttpResp(HttpResponse* resp) {
    if (resp == NULL)
        return false;
    if (resp->body != NULL)
        free(resp->body);
    free(resp);
    return true;
}

const char* statusCodeToMsg(int code) {
    switch(code) {
        case 200:
        return "OK";
        case 400:
        return "Bad Request";
        case 401:
        return "Unauthorized";
        case 403:
        return "Forbidden";
        case 404:
        return "Not Found";
        case 405:
        return "Method Not Allowed";
        case 500:
        return "Internal Server Error";
        default:
        return "Unknown Status Code";
    }
}

char* compileHttpResp(HttpResponse* resp) {
    char* rawResp = calloc(1, RAW_RESPONSE_MAX_SIZE+1);
    long bodySize = resp->binaryBodySize == -1 ? strlen(resp->body) : resp->binaryBodySize;
    long actualHeaderSize;

    // Write HTTP response as a raw string, only include WWW-Authenticate header if it is provided
    if (resp->headers.wwwAuthenticate == NULL) {
        actualHeaderSize = snprintf(rawResp, RAW_RESPONSE_MAX_SIZE, "HTTP/1.1 %d %s\r\nContent-Type: %s\r\nContent-Length: %ld\r\nConnection: close\r\n\r\n",\
            resp->statusCode, statusCodeToMsg(resp->statusCode), resp->headers.contentType, bodySize);
    } else {
        actualHeaderSize = snprintf(rawResp, RAW_RESPONSE_MAX_SIZE, "HTTP/1.1 %d %s\r\nContent-Type: %s\r\nContent-Length: %ld\r\nConnection: close\r\nWWW-Authenticate: %s\r\n\r\n",\
            resp->statusCode, statusCodeToMsg(resp->statusCode), resp->headers.contentType, bodySize, resp->headers.wwwAuthenticate);
    }
    memcpy(&rawResp[actualHeaderSize], resp->body, bodySize);
    resp->binaryBodySize = bodySize + actualHeaderSize;

    // ensure the raw response is properly terminated
    rawResp[RAW_RESPONSE_MAX_SIZE] = 0;
    return rawResp;
}

HttpRequest* newHttpReq() {
    HttpRequest* req = malloc(sizeof(HttpRequest));
    return req;
}

bool destroyHttpReq(HttpRequest* req) {
    if (req == NULL)
        return false;
    if (req->method != NULL)
        free(req->method);
    if (req->url != NULL)
        free(req->url);
    if (req->body != NULL)
        free(req->body);
    if (req->httpVersion != NULL)
        free(req->httpVersion);
    if (req->headers.host != NULL)
        free(req->headers.host);
    if (req->headers.authorization != NULL)
        free(req->headers.authorization);
    if (req->ip != NULL)
        free(req->ip);
    free(req);
    return true;
}

int getMethod(HttpRequest* req, char** buffer) {
    char* result;
    int len = sliceStr(*buffer, ' ', &result);
    if (len <= 0)
        return -1;
    req->method = result;
    *buffer += len + 1;
    return len;
}

int getUrl(HttpRequest* req, char** buffer) {
    char* result;
    int len = sliceStr(*buffer, ' ', &result);
    if (len <= 0)
        return -1;
    req->url = result;
    *buffer += len + 1;
    return len;
}

int getVersion(HttpRequest* req, char** buffer) {
    char* result;
    int len = sliceStrNewline(*buffer, &result);
    if (len <= 0)
        return -1;
    req->httpVersion = result;
    *buffer += len + 2;
    return len;
}

int getHeaders(HttpRequest* req, char** buffer) {
    char* headersStart = *buffer;
    char* result;
    while (**buffer != '\0') {
        int len = sliceStr(*buffer, ':', &result) + 1; // Get name of Http header
        *buffer += len; // skip length of header name and the trailing colon
        printf("Header: %s\n", result);
        if (strcmp(result, "Host") == 0) {
            free(result);
            int spaceLen = skipStrWhile(*buffer, ' '); // skip spaces following colon of current header
            *buffer += spaceLen;
            int valLen = sliceStrNewline(*buffer, &result) + 2;
            req->headers.host = result;
            *buffer += valLen;
        } else if (strcmp(result, "Authorization") == 0) {
            free(result);
            int spaceLen = skipStrWhile(*buffer, ' '); // skip spaces following colon of current header
            *buffer += spaceLen;
            int valLen = sliceStrNewline(*buffer, &result) + 2;
            req->headers.authorization = result;
            *buffer += valLen;
        } else {
            free(result);
            int headerLen = sliceStrNewline(*buffer, &result) + 2;
            *buffer += headerLen;
        }

        if ((*buffer)[0] == '\r' && (*buffer)[1] == '\n') {
            *buffer += 2;
            break;
        }
    }

    int totalLen = (*buffer) - headersStart;
    return totalLen;
}

int getBody(HttpRequest* req, char** buffer) {
    int bodyLen = strlen(*buffer);
    req->body = malloc(bodyLen);
    strcpy(req->body, *buffer);
    return bodyLen;
}

HttpRequest* readHttpReq(char** buffer) {
    char* oldBuffer = *buffer;
    HttpRequest* req = newHttpReq();
    getMethod(req, buffer);
    printf("Method: %s\n", req->method);
    getUrl(req, buffer);
    printf("URL: %s\n", req->url);
    getVersion(req, buffer);
    printf("Version: %s\n", req->httpVersion);
    getHeaders(req, buffer);
    printf("Host: %s\n", req->headers.host);
    getBody(req, buffer);
    printf("Body: %s\n", req->body);
    printf("\n");
    free(oldBuffer);
    return req;
}
