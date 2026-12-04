#ifndef ACCESS_HANDLER_H
#define ACCESS_HANDLER_H

#include <stdint.h>

#include "http_prot.h"
#include "req_handler.h"

// Takes a base64 string and returns its decoded output.
// Note: the returned output is an array of raw bytes and cannot be printed as is even if the encoded data is a string.
uint8_t* decodeBase64(const char* in, size_t inLen, size_t* outLen);

// Checks if a page with the given URL has access controls on it.
// Returns true if the no error was encountered, false otherwise.
// If no error is encountered, result is populated with whether the page is restricted or not.
bool checkPageRestricted(char* url, bool* result);

// Parses and decodes the credentials given in an Authorization request header.
// Returns true if the credentials were present and able to be decoded.
// Returns false if there were no credentials or they were unable to be decoded.
// *name and *pass are assumed to be buffers of sufficient size to store the decoded
// username and password.
bool decodeCredentials(HttpRequest* req, char** name, char** pass);

// Checks the given credentials.
// Returns true if credentials are valid, false otherwise.
bool validateCredentials(char* name, char* pass, bool* userValidated);

ReqHandler* accessHandler();

#endif
