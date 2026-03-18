#include "memory_handler.h"

// Initialisation du gestionnaire de mémoire
MemoryHandler *memory_init(int size) {
    MemoryHandler* memoire = (MemoryHandler*)malloc(sizeof(MemoryHandler));
    if (memoire == NULL) {
        printf("Erreur d'allocation\n");
        return NULL;
    }
    
    // Allocation du tableau de mémoire
    memoire->memory = (void**)malloc(size * sizeof(void*));
    if (memoire->memory == NULL) {
        printf("Erreur d'allocation\n");
        free(memoire);
        return NULL;
    }
    for(int i = 0;i<size;i++){
    	memoire->memory[i] = NULL;
    }
    
    // Création de la liste des segments libres (initialement, un seul segment qui prend toute la mémoire)
    memoire->free_list = (Segment*)malloc(sizeof(Segment));
    if (memoire->free_list == NULL) {
        printf("Erreur d'allocation\n");
        free(memoire->memory);
        free(memoire);
        return NULL;
    }

    memoire->total_size = size;
    memoire->free_list->start = 0;
    memoire->free_list->size = size;
    memoire->free_list->next = NULL;

    // Création de la table de hachage des segments alloués
    memoire->allocated = hashmap_create();
    if (memoire->allocated == NULL) {
        printf("Erreur d'allocation de la table de hachage\n");
        free(memoire->free_list);
        free(memoire->memory);
        free(memoire);
        return NULL;
    }

    return memoire;
}


// Recherche d'un segment libre contenant l’intervalle [start, start + size)
// Renvoie le segment trouvé et remplit *prev avec le précédent dans la liste
Segment* find_free_segment(MemoryHandler* handler, int start, int size, Segment** prev) {
    Segment* courant = handler->free_list;
    *prev = NULL;

    while (courant != NULL) {
        if ((courant->start <= start) && ((courant->start + courant->size) >= (start + size))) {
            return courant;
        }
        *prev = courant;
        courant = courant->next;
    }
    
    // Aucun segment disponible trouvé
    printf("Aucun segment existant\n");
    return NULL;
}

// Création d'un segment mémoire nommé
int create_segment(MemoryHandler *handler, const char *name, int start, int size) {
    if (!handler || !name || size <= 0) {
        printf("Paramètres invalides\n");
        return 1;
    }

    // Vérifie que le segment reste dans les limites de la mémoire
    if (start < 0 || (start + size) > handler->total_size) {
        printf("Position de départ ou taille invalide\n");
        return 1;
    }

    Segment *prev = NULL;
    Segment *free_seg = find_free_segment(handler, start, size, &prev);

    if (!free_seg) {
        return 1;
    }
    
    // Création du nouveau segment alloué
    Segment *new_seg = (Segment*)malloc(sizeof(Segment));
    if (!new_seg) {
        printf("Échec d'allocation du segment\n");
        return 1;
    }

    new_seg->start = start;
    new_seg->size = size;
    new_seg->next = NULL;

    // Ajout du segment dans la table de hachage
    if (hashmap_insert(handler->allocated, name, new_seg) != 0) {
        printf("Erreur lors de l'insertion dans la table\n");
        free(new_seg);
        return 1;
    }

    // Mise à jour ou découpage du segment libre utilisé
    int free_start = free_seg->start;
    int free_end = free_seg->start + free_seg->size;

    if (free_start == start) {
        if (free_end == start + size) {
            if (prev) {
                prev->next = free_seg->next;
            } else {
                handler->free_list = free_seg->next;
            }
            free(free_seg);
        } else {
            free_seg->start = start + size;
            free_seg->size -= size;
        }
    } else {
        Segment *new_free_seg = (Segment*)malloc(sizeof(Segment));
        if (!new_free_seg) {
            printf("Échec d'allocation du segment libre\n");
            hashmap_remove(handler->allocated, name);
            free(new_seg);
            return 1;
        }
        new_free_seg->start = start + size;
        new_free_seg->size = free_end - (start + size);
        new_free_seg->next = free_seg->next;

        free_seg->size = start - free_seg->start;
        free_seg->next = new_free_seg;
    }

    return 0;
}

// Suppression du segment mémoire nommé
int remove_segment(MemoryHandler *handler, const char *name) {
   if (!handler || !name) {
       printf("Paramètres invalides\n");
       return 1;
   }
	
    int cle = simple_hash(name);
    int verif = cle;
    while(handler->allocated->table[cle].key != NULL){
     	if((handler->allocated->table[cle].key != TOMBSTONE) && (strcmp(handler->allocated->table[cle].key,name) == 0)){
     	   break;
	}
		
	    cle = (cle+1)%TABLE_SIZE;
	    if(verif == cle){
	        return 1;
	    }
    }
    Segment *seg = handler->allocated->table[cle].value;
    free(handler->allocated->table[cle].key);
    handler->allocated->table[cle].key = TOMBSTONE;
    handler->allocated->table[cle].value = TOMBSTONE;

    // Insertion dans la liste triée des segments libres
    Segment *current = handler->free_list;
    Segment *prev = NULL;
    while (current && current->start < seg->start) {
        prev = current;
        current = current->next;
    }
	seg->next = current;

    // Fusion avec le segment précédent si contigu, liaison avec sinon
    if (prev != NULL){
    	if(prev->start + prev->size == seg->start){
    	
        	prev->size += seg->size;
        	prev->next = seg->next;
        	free(seg);
        	seg = prev;
        }
        else{
        	prev->next = seg;
        }
    }
    else{
    	handler->free_list = seg;
    }

    // Fusion avec le segment suivant si contigu, liaison avec sinon
    if ((seg->next != NULL) && (seg->start + seg->size == seg->next->start)) {
        Segment *next = seg->next;
        seg->size += next->size;
        seg->next = next->next;
        free(next);
    }

    return 0;
}

// Libération de toute la mémoire allouée par le gestionnaire de mémoire
void memory_handler_destroy(MemoryHandler *handler) {
    if (!handler) return;

    // Libération des blocs mémoire
    for (int i = 0; i < handler->total_size; i++) {
        if ((handler->memory[i] != NULL) && (handler->memory[i] != TOMBSTONE)) {
            free(handler->memory[i]);
            handler->memory[i] = NULL;
        }
    }
    free(handler->memory);
    handler->memory = NULL;

    // Libération de tous les segments libres
    Segment *current = handler->free_list;
    while (current != NULL) {
        Segment *next = current->next;
        free(current);
        current = next;
    }
    
    // Déstruction de la table de hachage
    hashmap_destroy(handler->allocated);
    free(handler);
    handler = NULL;
}

