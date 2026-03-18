#include "execution.h"

int main() {
    CPU *cpu = setup_test_environment();
    if (!cpu) return 1;


    // Résolution des constantes
    ParserResult *res = parse("code.txt");
    printf("\nInstructions CODE (%d):\n", res->code_count);
    for (int i = 0; i < res->code_count; i++) {
        printf("  %s %s %s\n",
               res->code_instructions[i]->mnemonic,
               res->code_instructions[i]->operand1,
               res->code_instructions[i]->operand2);
    }
    
    resolve_constants(res);
    
    printf("\nInstructions CODE (%d):\n", res->code_count);
    for (int i = 0; i < res->code_count; i++) {
        printf("  %s %s %s\n",
               res->code_instructions[i]->mnemonic,
               res->code_instructions[i]->operand1,
               res->code_instructions[i]->operand2);
    }
    
    //Copie du tableau d'instructions
    Instruction **tab = malloc(res->code_count*sizeof(Instruction*));
    int taille = res->code_count;
    for(int i = 0;i<res->code_count;i++){
    	tab[i] = malloc(sizeof(Instruction));
    	tab[i]->mnemonic = strdup(res->code_instructions[i]->mnemonic);
    	tab[i]->operand1 = strdup(res->code_instructions[i]->operand1);
    	tab[i]->operand2 = strdup(res->code_instructions[i]->operand2);
    }
    
    // Allocation du segment de code
    
    free_parser_result(res);
    allocate_code_segment(cpu, tab, taille);

    // Exécution du programme
    run_program(cpu);
    
    for(int j = 0;j<taille;j++){
    	free(tab[j]->mnemonic);
    	tab[j]->mnemonic = NULL;
    	free(tab[j]->operand1);
    	tab[j]->operand1 = NULL;
    	free(tab[j]->operand2);
    	tab[j]->operand2 = NULL;
   }

    // Libérer la mémoire
    cpu_destroy(cpu);
    free(tab);
    return 0;
}

