#ifndef CPU_H
#define CPU_H

#include "parser.h"  // Pour Instruction

// Structure représentant le processeur simulé (CPU)
typedef struct {
    MemoryHandler* memory_handler; // Gestionnaire de mémoire
    HashMap *context;              // Table de hachage pour les registres
    HashMap *constant_pool;        // Table de hachage pour stocker les valeurs immédiates
} CPU;

// Fonctions pour initialiser et détruire le CPU
CPU *cpu_init(int memory_size);
void cpu_destroy(CPU *cpu);

// Fonctions pour stocker et récupérer des données
void* store(MemoryHandler *handler, const char *segment_name, int pos, void *data);
void* load(MemoryHandler *handler, const char *segment_name, int pos);

// Fonction pour allouer le segment de données
void allocate_data_variables(CPU *cpu, Instruction** data_instructions, int data_count);

// Fonction pour afficher le segment de données
void print_data_segment(CPU *cpu);

void afficher_registre(MemoryHandler *handler);
#endif // CPU_H




























