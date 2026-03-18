#include "parser.h"

int main() {
    ParserResult *res = parse("instructions.txt"); // À créer

    if (!res) {
        printf("Erreur lors du parsing\n");
        return 1;
    }
    printf("Instructions DATA (%d):\n", res->data_count);
    for (int i = 0; i < res->data_count; i++) {
        printf("  %s %s %s\n",
               res->data_instructions[i]->mnemonic,
               res->data_instructions[i]->operand1,
               res->data_instructions[i]->operand2);
    }

    printf("\nInstructions CODE (%d):\n", res->code_count);
    for (int i = 0; i < res->code_count; i++) {
        printf("  %s %s %s\n",
               res->code_instructions[i]->mnemonic,
               res->code_instructions[i]->operand1,
               res->code_instructions[i]->operand2);
    }

    free_parser_result(res);
    return 0;
}

