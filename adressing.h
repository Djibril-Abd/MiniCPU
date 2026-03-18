#ifndef ADRESSING_H
#define ADRESSING_H

#include <regex.h>
#include "cpu.h"

// Fonctions pour gérer les différents modes d'adressage
void *immediate_addressing(CPU *cpu, const char *operand);
void *register_addressing(CPU *cpu, const char *operand);
void *memory_direct_addressing(CPU *cpu, const char *operand);
void *register_indirect_addressing(CPU *cpu, const char *operand);

// Fonction pour simuler l'instruction MOV
void handle_MOV(CPU *cpu, void *src, void *dest);

//Création d'une structure CPU
CPU* setup_test_environment();

// Fonction pour résoudre automatiquement le mode d'adressage
void *resolve_addressing(CPU *cpu, const char *operand);

// Fonction utilitaire pour vérifier les correspondances regex
int matches(const char *pattern, const char *string);

#endif // ADRESSING_H

