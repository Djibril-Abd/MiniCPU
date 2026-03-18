#ifndef EXECUTION_H
#define EXECUTION_H

#include "adressing.h"

// Fonction pour résoudre les constantes dans les instructions
int resolve_constants(ParserResult *result);

// Fonction pour allouer et initialiser le segment de code
void allocate_code_segment(CPU *cpu, Instruction **code_instructions, int code_count);

// Fonction pour gérer l'exécution des instructions
int handle_instruction(CPU *cpu, Instruction *instr, void *src, void *dest);

// Fonction pour exécuter une instruction
int execute_instruction(CPU *cpu, Instruction *instr);

// Fonction pour récupérer l'instruction suivante
Instruction* fetch_next_instruction(CPU *cpu);

// Fonction pour exécuter le programme
int run_program(CPU *cpu);


// Fonction utilitaire pour supprimer les espaces en début et fin de chaîne
char *trim(char *str);

// Fonction utilitaire pour rechercher et remplacer des valeurs dans une chaîne
int search_and_replace(char **str, HashMap *values);

#endif // EXECUTION_H

