#ifndef GENERICHASHMAP_H
#define GENERICHASHMAP_H

#include <stdlib.h>
#include <string.h>
#include <stdio.h>

#define TABLE_SIZE 128
#define TOMBSTONE ((void*)-1)  // Marqueur pour les éléments supprimés

// Structure représentant une entrée de la table de hachage
typedef struct {
    char *key;
    void *value;
} HashEntry;

// Structure représentant la table de hachage
typedef struct {
    HashEntry *table;
    int size;
} HashMap;

// Fonctions de la table de hachage
unsigned long simple_hash(const char *str);
HashMap* hashmap_create();
int hashmap_insert(HashMap *map, const char *key, void *value);
void* hashmap_get(HashMap* map, const char* key);
int hashmap_remove(HashMap* map, const char* key);
void hashmap_destroy(HashMap *map);

#endif // GENERICHASHMAP_H






























