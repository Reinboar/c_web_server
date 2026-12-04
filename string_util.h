#ifndef STRING_UTIL_H
#define STRING_UTIL_H

// Creates a new string copied from the given string until the 1-character delimiter is encountered.
// Returns the length of the new string.
int sliceStr(char* str, char delim, char** result);

// Same as sliceStr except the delimiter is always a newline, which is 2 characters in HTTP requests.
// Returns the length of the new string.
int sliceStrNewline(char* str, char** result);

// Skip characters in string until the character specified in skip is encountered.
// Returns how many characters were skipped.
int skipStrWhile(char* str, char skip);

// Allocates a new string and copies the source string into it.
// Useful for assigning literal strings to pointers that are expected to be freed.
char* copyString(const char* src);

#endif
