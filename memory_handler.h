#ifndef MEMORYHANDLER_H
#define MEMORYHANDLER_H

#include "generic_hashmap.h" // Pour la table de hachage

// Structure représentant un segment mémoire
typedef struct Segment {
    int start;
    int size;
    struct Segment *next;
} Segment;

// Structure principale pour gérer la mémoire
typedef struct {
    void **memory;       // Tableau de pointeurs vers les blocs mémoire
    int total_size;      // Taille totale de la mémoire
    Segment *free_list;  // Liste chaînée des segments libres
    HashMap *allocated;  // Table de hachage pour les segments alloués
} MemoryHandler;

// Fonctions de gestion mémoire
MemoryHandler *memory_init(int size);
Segment* find_free_segment(MemoryHandler* handler, int start, int size, Segment** prev);
int create_segment(MemoryHandler *handler, const char *name, int start, int size);
int remove_segment(MemoryHandler *handler, const char *name);
void memory_handler_destroy(MemoryHandler *handler);

#endif // MEMORYHANDLER_H
