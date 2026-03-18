#include "generic_hashmap.h"

// Fonction de hachage simple : somme des codes ASCII modulo la taille
unsigned long simple_hash(const char *str) {
   int somme = 0;
   int i = 0;
   
   while(str[i] != '\0'){
      somme += (int)str[i];
      i++;
   }
   return somme % TABLE_SIZE;
}

// Création et initialisation une table de hachage
HashMap* hashmap_create() {
    HashMap* table_hachage = (HashMap*)malloc(sizeof(HashMap));
    if (!table_hachage) return NULL; // Allocation échouée

    table_hachage->table = (HashEntry*)malloc(sizeof(HashEntry) * TABLE_SIZE);
    if (!table_hachage->table) {
        free(table_hachage);
        return NULL;  // Allocation échouée pour le tableau
    }

    table_hachage->size = TABLE_SIZE;
	
    // Initialisation de chaque case avec des valeurs nulles
    for (int i = 0; i < TABLE_SIZE; i++) {
        table_hachage->table[i].key = NULL;
        table_hachage->table[i].value = NULL;
    }

    return table_hachage;
}

// Insertion une paire clé/valeur dans la table de hachage
int hashmap_insert(HashMap *map, const char *key, void *value) {
    if (!key || !map) return 1;

    int cle = simple_hash(key);
    int verif = cle;
    
    // Recherche d'une position libre ou à mettre à jour si la clé existe déjà
    while (map->table[cle].key != NULL && map->table[cle].key != (char*)TOMBSTONE) {
        if (strcmp(map->table[cle].key, key) == 0) {
            map->table[cle].value = value;
            return 0;
        }
        cle = (cle + 1) % map->size;
        
         // Si on boucle sur toute la table sans trouver de correspondance
        if(verif == cle){
            return 1;
        }
    }

    map->table[cle].key = strdup(key);  // Duplication de la clé
    map->table[cle].value = value;

    return 0;
}

// Récupération de la valeur associée à une clé
void* hashmap_get(HashMap* map, const char* key) {

	if(!map){
		printf("Table de hachage nulle\n");
		return NULL;
	}
	if(!key){
		printf("clé nulle, accès à un element impossible\n");
		return NULL;
	}
	int cle = simple_hash(key);
	int i = cle;
	while(map->table[cle].key != NULL){
		if((map->table[cle].key != TOMBSTONE) && (strcmp(map->table[i].key,key) == 0)){
			break;
		}
		i = (i+1)%TABLE_SIZE;
		if (i == cle){ // boucle complète sans succès
			printf("L'element cherché n'existe pas\n");
			return NULL;
		}
	}
	cle = i;
	return map->table[cle].value;
}

// Suppression d'une entrée de la table de hachage
int hashmap_remove(HashMap* map, const char* key) {
    if(!map){
		printf("Table de hachage nulle\n");
		return 1;
	}
	if(!key){
		printf("clé nulle, accès à un element impossible\n");
		return 1;
	}

    int cle = simple_hash(key);
    int verif = cle;

    // Recherche de la clé avec gestion des collisions
    while(map->table[cle].key != NULL) {
        if ((map->table[cle].key != TOMBSTONE) && (strcmp(map->table[cle].key, key) == 0)) {
            free(map->table[cle].key);
            free(map->table[cle].value);
            map->table[cle].key = TOMBSTONE; // Marque l'entrée comme supprimée
            map->table[cle].value = TOMBSTONE;
            return 0;
        }
        cle = (cle + 1) % map->size;

        if(verif == cle){   // Boucle complète
            return 1; 
        }
    }

    return 1;
}

// Libération toute la mémoire de la table de hachage
void hashmap_destroy(HashMap *map) {
    if (!map) return;

    for (int i = 0; i < map->size; i++) {
        if (map->table[i].key != NULL && map->table[i].key != TOMBSTONE) {
            free(map->table[i].key);
            map->table[i].key = NULL;
        }
        if (map->table[i].value != NULL && map->table[i].value != TOMBSTONE) {
            free(map->table[i].value);
            map->table[i].value = NULL;
        }
    }

    free(map->table);
    map->table = NULL;
    free(map);
    map = NULL;
}


