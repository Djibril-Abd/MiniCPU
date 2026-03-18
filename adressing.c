#include "adressing.h"

// Fonction utilitaire pour vérifier les correspondances regex
int matches(const char *pattern, const char *string) {
    regex_t regex;
    int result = regcomp(&regex, pattern, REG_EXTENDED);
    if (result) {
        fprintf(stderr, "Regex compilation failed for pattern: %s\n", pattern);
        return 0;
    }
    result = regexec(&regex, string, 0, NULL, 0);
    regfree(&regex);
    return result == 0;
}

// Adressage immédiat : valeur entière directement fournie
void *immediate_addressing(CPU *cpu, const char *operand) {

	int verif = matches("^[0-9]+$",operand);
	if(verif == 0){
		return NULL;
	}
	int *stored_value = malloc(sizeof(int));
	*stored_value = atoi(operand);
    hashmap_insert(cpu->constant_pool,operand,stored_value);
	return stored_value;

}

// Adressage par registre : AX, BX, CX, DX
void *register_addressing(CPU *cpu, const char *operand) {

    int verif = matches("^[A-D]X$",operand);
	if(verif == 0){
		return NULL;
	}
	
	void *res = hashmap_get(cpu->context,operand);
	return res;	
}


// Adressage direct
void *memory_direct_addressing(CPU *cpu, const char *operand) {
    if (matches("^\\[[0-9]+\\]$", operand)) {
        char inst[256];
        strncpy(inst,operand+1,strlen(operand)-2);
        inst[strlen(operand)-2] = '\0';
        int pos = atoi(inst);
        return load(cpu->memory_handler, "DS", pos);
    }
    return NULL;
}


// Adressage direct : accès mémoire directe via [position]
void *register_indirect_addressing(CPU *cpu, const char *operand) {

    if (matches("^\\[[A-Z]X\\]$", operand)) {
        char reg_name[3];
        strncpy(reg_name,operand+1,strlen(operand)-2);
        reg_name[2] = '\0';
        void* reg_value = hashmap_get(cpu->context,reg_name);
        if (reg_value) {
            return load(cpu->memory_handler, "DS", *(int*)reg_value);
        }
    }
    return NULL;
}

// Simulation de l'instruction MOV
void handle_MOV(CPU *cpu, void *src, void *dest) {
    if ((src != NULL) && (dest != NULL)) {
        *(int*)dest = *(int*)src;
    }
}

//Création d'une structure CPU
CPU* setup_test_environment(){

	CPU * cpu = cpu_init(1024) ;
	if (!cpu) {
		printf ("Error : CPU initialization failed \n") ;
		return NULL ;
	}		
	
	// Initialiser les registres avec des valeurs specifiques
	int * ax = ( int*)hashmap_get(cpu->context, "AX") ;
	int * bx = ( int*)hashmap_get(cpu->context, "BX") ;
	int * cx = ( int*)hashmap_get(cpu->context, "CX") ;
	int * dx = ( int*)hashmap_get(cpu->context, "DX") ;

	*ax = 3;
	*bx = 6;
	*cx = 100;
	*dx = 0;

	// Creer et initialiser le segment de donnees
	if (! hashmap_get ( cpu->memory_handler->allocated , "DS" ) ) {
		create_segment ( cpu->memory_handler , "DS" , 0 , 20) ;
		// Initialiser le segment de donnes avec des valeurs de test
		for ( int i = 0; i < 10; i ++) {
			int *value = (int*)malloc(sizeof(int)) ;
			*value = i*10 + 5; // Valeurs 5, 15, 25, 35...
			store(cpu->memory_handler , "DS" ,i ,value ) ;
		}
	}
	printf ("Test environment initialized .\n") ;
	return cpu ;
}


// Résolution automatique du mode d'adressage
void *resolve_addressing(CPU *cpu, const char *operand) {

    void *result = immediate_addressing(cpu, operand);
    if (result) return result;

    result = register_addressing(cpu, operand);
    if (result) return result;

    result = memory_direct_addressing(cpu, operand);
    if (result) return result;

    result = register_indirect_addressing(cpu, operand);
    if (result) return result;

    printf("Pas de correspondance\n");
    return NULL;
}

