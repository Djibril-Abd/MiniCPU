#include "generic_hashmap.h"

int main() {
    HashMap *map = hashmap_create();

    // Insertion de données
    char *value1 = strdup("Valeur 1");
    char *value2 = strdup("Valeur 2");
    hashmap_insert(map, "cle1", value1);
    hashmap_insert(map, "cle2", value2);

    // Récupération
    char *result = (char*)hashmap_get(map, "cle1");
    if (result) {
        printf("Valeur associee a cle1 : %s\n", result);
    }

    // Suppression
    hashmap_remove(map, "cle1");
    // Vérification après suppression
    result = (char*)hashmap_get(map, "cle1");
    if (!result) {
        printf("cle1 a bien ete supprimee.\n");
    }

    // Nettoyage
    hashmap_destroy(map);
    return 0;
}

