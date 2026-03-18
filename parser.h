#ifndef PARSER_H
#define PARSER_H

#include "memory_handler.h"  // Pour HashMap et fonctions associées

#define MAX_LINE_LEN 256

typedef struct {
    char *mnemonic;
    char *operand1;
    char *operand2;
} Instruction;

typedef struct {
    Instruction **data_instructions;
    Instruction **code_instructions;
    int data_count;
    int code_count;
    HashMap *labels;
    HashMap *memory_locations;
} ParserResult;

// Fonctions
Instruction *parse_data_instruction(const char *line, HashMap *memory_locations);
Instruction *parse_code_instruction(const char *line, HashMap *labels, int code_count);
ParserResult *parse(const char *filename);
void free_parser_result(ParserResult *result);

#endif //PARSER_H
