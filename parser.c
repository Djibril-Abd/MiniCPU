#include "parser.h"

// Analyse d'une instruction de la section .data
Instruction *parse_data_instruction(const char *line, HashMap *memory_locations) {

    Instruction *instr = malloc(sizeof(Instruction));
    if (!instr) return NULL;


    	static int count = 0; // Compteur d’adresse de mémoire simulée
	char e[256],f[256],g[256];
	int i = 0;
	int cpt = 0;
	
	// Lecture des trois parties de l'instruction (ex: nom, opérande1, opérande2)
	sscanf(line,"%s %s %s",e,f,g);
	instr->mnemonic = strdup(e);
	instr->operand1 = strdup(f);
	instr->operand2 = strdup(g);
	
	// Comptage du nombre de valeurs à stocker (séparées par des virgules dans operand2)
	while(instr->operand2[i] != '\0'){
		if(instr->operand2[i] == ','){
			cpt++;
		}
		i = i+1;
	}
	
	cpt++; // Car on a une valeur de plus que de virgules
	
	// Enregistrement l'adresse de début du segment dans la hashmap
	int *p = malloc(sizeof(int));;
	*p = count;
	hashmap_insert(memory_locations,e,p);
	
	count+=cpt;// Mise à jour du compteur d'adresse
	return instr;
}


// Analyse d'une instruction de la section .code
Instruction *parse_code_instruction(const char *line, HashMap *labels, int code_count) {

    Instruction *instr = malloc(sizeof(Instruction));
    if (!instr) return NULL;

	char c[256],d[256],e[256],f[256],g[256];
	
	sscanf(line,"%[^:]: %[^\n]",c,d);
	
	int verif = strcmp(line,c); // Si la ligne contient un label suivi d'une instruction, les chaines ne seront pas les mêmes
	
	if(verif == 0){
	
		// Ligne sans label : juste une instruction
		sscanf(line,"%[^ ] %[^\n]\n",e,c);
		verif = sscanf(c,"%[^,],%[^\n]\n",f,g);
		
		 // S'il y a une seule opérande
		if(verif == 1){
			instr->mnemonic = strdup(e);
			instr->operand1 = strdup(f);
			instr->operand2 = strdup("");
			return instr;
		}
	}
	else{
		// Ligne avec label
		sscanf(d,"%[^ ] %[^,],%[^\n]\n",e,f,g);
		
		// Sauvegarde du label avec son adresse dans la hashmap
		int *po =malloc(sizeof(int));
		*po = code_count;
		hashmap_insert(labels,c,po);
	}
	instr->mnemonic = strdup(e);
	instr->operand1 = strdup(f);
	instr->operand2 = strdup(g);
	return instr;
}


// Analyse complète d’un fichier contenant des sections .data et .code
ParserResult *parse(const char *filename) {

    	FILE *file = fopen(filename,"r");
	if(file == NULL){
		return NULL;
	}
	ParserResult *result = malloc(sizeof(ParserResult));
	char e[256];
	result->data_count = 0;
	result->code_count = 0;
	result->data_instructions = NULL;
	result->code_instructions = NULL;
	result->labels = hashmap_create();
	result->memory_locations = hashmap_create();
	
	// Vérifie que les allocations sont bien réussies
    	if (!result->labels || !result->memory_locations) {
        	free_parser_result(result);
        	fclose(file);
        	return NULL;
    	}

	// Lecture du .DATA
	fgets(e,256,file);
	if(strcmp(e,".DATA\n") == 0){
		fgets(e,256,file);
		while(strcmp(e,".CODE\n") != 0){
			result->data_instructions = realloc(result->data_instructions,(result->data_count+1)*sizeof(Instruction*));
			result->data_instructions[result->data_count] =  parse_data_instruction(e,result->memory_locations);
			result->data_count++;
			fgets(e,256,file);
		}
		
		// Lecture du .CODE
		while(fgets(e,256,file)){
			result->code_instructions = realloc(result->code_instructions,(result->code_count+1)*sizeof(Instruction*));
			result->code_instructions[result->code_count] =  parse_code_instruction(e,result->labels,result->code_count);
			result->code_count++;
		}
		fclose(file);
		return result;
	}
	
	// Si le fichier ne commence pas par .DATA
    	hashmap_destroy(result->labels);
   	hashmap_destroy(result->memory_locations);
	fclose(file);
	printf("Echoue\n");
	return NULL;
}

// Libération complète d’un ParserResult
void free_parser_result(ParserResult *result) {
    if (!result) return;

    // Libération des instructions .data
    for (int i = 0; i < result->data_count; i++) {
        if (result->data_instructions[i]) {
            free(result->data_instructions[i]->mnemonic);
            free(result->data_instructions[i]->operand1);
            free(result->data_instructions[i]->operand2);
            free(result->data_instructions[i]);
            result->data_instructions[i] = NULL;
        }
    }
    free(result->data_instructions);
    result->data_instructions = NULL;

    // Libération des instructions .code
    for (int i = 0; i < result->code_count; i++) {
        if (result->code_instructions[i]) {
            free(result->code_instructions[i]->mnemonic);
            free(result->code_instructions[i]->operand1);
            free(result->code_instructions[i]->operand2);
            free(result->code_instructions[i]);
            result->code_instructions[i] = NULL;
        }
    }
    free(result->code_instructions);
    result->code_instructions = NULL;

    // Libérations des tables de hachage et la structure principale
    hashmap_destroy(result->labels);
    hashmap_destroy(result->memory_locations);
    free(result);
    result = NULL;
}

