#include "cpu.h"

int main() {
    // Initialisation du CPU avec une taille de mémoire de 1024
    CPU *cpu = cpu_init(1024);
    if (!cpu) {
        printf("Erreur : impossible d'initialiser le CPU\n");
        return 1;
    }

    // Analyse du fichier contenant les sections .data et .code
    ParserResult *result = parse("instructions.txt");
    if (!result) {
        printf("Erreur : impossible d'analyser le fichier\n");
        cpu_destroy(cpu);
        return 1;
    }

    // Allocation du segment de données en fonction des déclarations récupérées par le parser
    allocate_data_variables(cpu, result->data_instructions, result->data_count);

    // Affichage du segment de données
    print_data_segment(cpu);

    // Libération des ressources
    free_parser_result(result);
    cpu_destroy(cpu);

    return 0;
}


