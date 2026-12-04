#ifndef HASH_TABLE_H
#define HASH_TABLE_H

#include <stdbool.h>
#include <stddef.h>

// Linked list node contained in an individual hash table bucket
typedef struct HashTableLink {
    const char* key;
    void* value;
    struct HashTableLink* next;
} HashTableLink;

typedef struct HashTable {
    size_t numBuckets;
    HashTableLink** buckets; // array of HashTableLink pointers
} HashTable;

// Creates and returns a newly allocated HashTable structure with a number of buckets equal to numBuckets.
HashTable* createHashTable(size_t numBuckets);

// Frees the given HashTable's internal links and then the HashTable struct itself.
// Note: this will not free any key or value strings, these are assumed to either be const or managed by the user.
void destroyHashTable(HashTable* ht);
void printHashTable(HashTable* ht);

// Retrieves the value from the given hash table that is associated with the given key.
// Returns the associated value on success, returns NULL if the key does not exist.
void* getElement(HashTable* ht, const char* key);

// Inserts a new element into a hash table with the given key and value
// Returns false if NULL is given as the hash table or if an element with
//   given key already exists. Returns true otherwise
bool insertElement(HashTable* ht, const char* key, void* value);

// Replaces the value of the given key with a new value
// Returns the old value at the given key, NULL if the element does not exist
void* replaceElement(HashTable* ht, const char* key, void* value);

// Deletes the element in the hash table at the given key
// Returns the old value of the given key, returns NULL if the element does not exist
void* deleteElement(HashTable* ht, const char* key);

#endif
