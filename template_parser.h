#ifndef TEMPLATE_PARSER_H
#define TEMPLATE_PARSER_H

#include "hash_table.h"
#include "req_handler.h"

/**** Template Syntax ****
 *
 * Rendering a template with a name inside nested curly braces will replace that syntax with the associated value, if it exists within the given hash table.
 *
 * For example:
 * <p>This is your IP address: {{ip}}</p>
 *
 * Should result in the final HTML of:
 * <p>This is your IP address: 127.0.0.1</p>
 *
 * If you are connecting from localhost, of course.
 *
 * Rendering a template with a filename inside braces in a format like {#template.html}} will instead replace that syntax with the contents of
 * the named file, if it exists within the server's web directory.
 *
 */

// Recursively replaces template syntax in the source string with their associated values.
// Returns the fully rendered string on success, returns NULL if an error is encountered during rendering.
char* renderTemplate(char* src, HashTable* ht);

ReqHandler* templateHandler();

#endif
