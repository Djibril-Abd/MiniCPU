#include "execution.h"


// Fonction utilitaire pour supprimer les espaces en début et fin de chaîne
char *trim(char *str) {
    while (*str == ' ' || *str == '\t' || *str == '\n' || *str == '\r') str++;
    char *end = str + strlen(str) - 1;
    while (end > str && (*end == ' ' || *end == '\t' || *end == '\n' || *end == '\r')) {
        *end = '\0';
        end--;
    }
    return str;
}


// Fonction utilitaire pour rechercher et remplacer des valeurs dans une chaîne
int search_and_replace(char **str, HashMap *values) {
    if (!str || !*str || !values) return 0;
    int replaced = 0;
    char *input = *str;

    // Iterate through all keys in the hashmap
    for (int i = 0; i < values->size; i++) {
        if (values->table[i].key && values->table[i].key != (void *)-1) {
            char *key = values->table[i].key;
            int value = (int)(long)values->table[i].value;

            // Find potential substring match
            char *substr = strstr(input, key);
            if (substr) {
                // Construct replacement buffer
                char replacement[64];
                snprintf(replacement, sizeof(replacement), "%d", value);

                // Calculate lengths
                int key_len = strlen(key);
                int repl_len = strlen(replacement);
                int remain_len = strlen(substr + key_len);

                // Create new string
                char *new_str = (char *)malloc(strlen(input) - key_len + repl_len + 1);
                strncpy(new_str, input, substr - input);
                new_str[substr - input] = '\0';
                strcat(new_str, replacement);
                strcat(new_str, substr + key_len);

                // Free and update original string
                free(input);
                *str = new_str;
                input = new_str;

                replaced = 1;
            }
        }
    }

    // Trim the final string
    if (replaced) {
        char *trimmed = trim(input);
        if (trimmed != input) {
            memmove(input, trimmed, strlen(trimmed) + 1);
        }
    }

    return replaced;
}


// Résolution des constantes dans les instructions
int resolve_constants(ParserResult *result) {
    for (int i = 0; i < result->code_count; i++) {
        Instruction *instr = result->code_instructions[i];
        if (instr->operand1) search_and_replace(&instr->operand1, result->labels);
        if (instr->operand2) search_and_replace(&instr->operand2, result->memory_locations);
    }
    return 0;
}


// Allocation le segment de code en mémoire et initialisation du pointeur d’instruction IP
void allocate_code_segment(CPU *cpu, Instruction **code_instructions, int code_count) {
    int start = cpu->memory_handler->free_list->start;
    create_segment(cpu->memory_handler, "CS", start, code_count);
    for (int i = 0; i < code_count; i++) {
        store(cpu->memory_handler, "CS", i, code_instructions[i]);
    }
    void* ip = hashmap_get(cpu->context,"IP");
    *(int*)ip = 0;   // IP pointe sur la première instruction
}


// Gestion de l'exécution des instructions
int handle_instruction(CPU *cpu, Instruction *instr, void *src, void *dest) {

    int *ip = (int *) hashmap_get(cpu->context, "IP");
    int *zf = (int *) hashmap_get(cpu->context, "ZF");
    int *sf = (int *) hashmap_get(cpu->context, "SF");

    if(strcmp(instr->mnemonic, "MOV") == 0) {
        *(int *)dest = *(int *)src;
    } else if (strcmp(instr->mnemonic, "ADD") == 0) {
        *(int *)dest += *(int *)src;
    } else if (strcmp(instr->mnemonic, "CMP") == 0) {
        int result = *(int *)dest - *(int *)src;
        if(result == 0){
        	*zf = 1 ;
        }else if (result < 0){
        	*sf = 1;
        }
    } else if (strcmp(instr->mnemonic, "JMP") == 0) {
        *ip = *(int *)dest;
    } else if (strcmp(instr->mnemonic, "JZ") == 0) {
        if (*zf == 1) *ip = *(int *)dest;
    } else if (strcmp(instr->mnemonic, "JNZ") == 0) {
        if (*zf == 0) *ip = *(int *)dest;
    } else if (strcmp(instr->mnemonic, "HALT") == 0) {
    	Segment *cs = (Segment*)hashmap_get(cpu->memory_handler->allocated, "CS");
        *ip = cs->size;
    } else {
        printf("Instruction pas connu: %s\n", instr->mnemonic);
        return 1;
    }

    return 0;
}


// Exécution une instruction : résolution des opérandes + traitement
int execute_instruction(CPU *cpu, Instruction *instr) {

    void *src = resolve_addressing(cpu, instr->operand2);
    void *dest = resolve_addressing(cpu, instr->operand1);
    return handle_instruction(cpu, instr, src, dest);
}


// Récupération l'instruction pointée par IP et avance IP
Instruction* fetch_next_instruction(CPU *cpu) {
    int *ip = (int *)hashmap_get(cpu->context, "IP");
    Segment *cs = (Segment *)hashmap_get(cpu->memory_handler->allocated,"CS");
    if (!ip || *ip < 0 || *ip >= cs->size) {
        return NULL;
    }
    Instruction *instr = (Instruction *)load(cpu->memory_handler, "CS", *ip);
    (*ip)++;  // Avancement de IP
    return instr;
}


// Exécution toutes les instructions du programme tant que HALT ou fin atteinte
int run_program(CPU *cpu) {

    printf("État initial du CPU :\n");
    print_data_segment(cpu);
    Instruction *instr = fetch_next_instruction(cpu);
    while (instr != NULL) {

        printf("Instruction : %s %s %s\n", instr->mnemonic, instr->operand1, instr->operand2);
	
	// Pause interactive pour observer instruction par instruction
        char input = getchar();
        if (input == 'q') break;

        execute_instruction(cpu, instr);
        instr = fetch_next_instruction(cpu);
    }

    printf("État final du CPU :\n");
    print_data_segment(cpu);
    return 0;
}

