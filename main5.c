#include "adressing.h"

int main() {
    CPU *cpu = setup_test_environment();
    if (!cpu) return 1;
    // Test de l'adressage immédiat
    void *src = resolve_addressing(cpu, "4");
    void *dest = resolve_addressing(cpu, "AX");
    handle_MOV(cpu, src, dest);
    printf("AX après l'instruction MOV AX, 42: %d\n", *(int *)hashmap_get(cpu->context,"AX"));

    // Test de l'adressage par registre
    src = resolve_addressing(cpu, "BX");
    dest = resolve_addressing(cpu, "CX");
    handle_MOV(cpu, src, dest);
    printf("CX après l'instruction MOV CX,BX: %d\n", *(int *)hashmap_get(cpu->context,"CX"));

    // Test de l'adressage direct
    src = resolve_addressing(cpu, "[2]");
    dest = resolve_addressing(cpu, "DX");
    handle_MOV(cpu, src, dest);
    printf("DX après l'instruction MOV DX, [2]: %d\n", *(int *)hashmap_get(cpu->context,"DX"));

    // Test de l'adressage indirect par registre
    src = resolve_addressing(cpu, "[AX]");
    dest = resolve_addressing(cpu, "BX");
    handle_MOV(cpu, src, dest);
    printf("BX après l'instruction MOV BX, [AX]: %d\n", *(int *)hashmap_get(cpu->context,"BX"));

    // Libérer la mémoire
    cpu_destroy(cpu);
    return 0;
}

