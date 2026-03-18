#include "cpu.h"

// Initialisation d'un CPU
CPU *cpu_init(int memory_size) {
    CPU *cpu = (CPU *)malloc(sizeof(CPU));
    if (!cpu) {
        printf("Erreur d'allocation du CPU\n");
        return NULL;
    }
    
    // Initialisation du gestionnaire de mémoire
    cpu->memory_handler = memory_init(memory_size);
    if (!cpu->memory_handler) {
        printf("Erreur d'initialisation du gestionnaire de mémoire\n");
        free(cpu);
        return NULL;
    }

    // Initialisation du contexte (table des registres)
    cpu->context = hashmap_create();
    if (!cpu->context) {
        printf("Erreur d'initialisation du contexte du CPU\n");
        memory_handler_destroy(cpu->memory_handler);
        free(cpu);
        return NULL;
    }

    // Initialisation du constant pool
    cpu->constant_pool = hashmap_create();
    if (!cpu->constant_pool) {
        printf("Erreur d'initialisation du constant pool\n");
        hashmap_destroy(cpu->context);
        memory_handler_destroy(cpu->memory_handler);
        free(cpu);
        return NULL;
    }
    
    // Création de la table de hachage contenant les registres en leur associant la valeur zéro.
    char *regs[] = { "AX", "BX", "CX", "DX", "IP", "ZF", "SF" };
    for (int i = 0; i < 7; i++) {
        int *val = malloc(sizeof(int));
        *val = 0;
        hashmap_insert(cpu->context, regs[i], val);
    }

    return cpu;
}


// Libération de toute la mémoire associée au CPU
void cpu_destroy(CPU *cpu) {
    if (!cpu) return;

    memory_handler_destroy(cpu->memory_handler);
    hashmap_destroy(cpu->context);
    hashmap_destroy(cpu->constant_pool);
    free(cpu);
    cpu = NULL;
}


// Stockage de données dans un segment mémoire
void* store(MemoryHandler *handler, const char *segment_name, int pos, void *data) {
    Segment *segment = (Segment *)hashmap_get(handler->allocated, segment_name);
    if (!segment || pos < 0 || pos >= segment->size) {
        printf("Position invalide ou segment introuvable\n");
        return NULL;
    }

    handler->memory[segment->start + pos] = data;
    return data;
}


// Chargement d'une donnée depuis un segment mémoire
void* load(MemoryHandler *handler, const char *segment_name, int pos) {
    Segment *segment = (Segment *)hashmap_get(handler->allocated, segment_name);
    if (!segment || pos < 0 || pos >= segment->size) {
        printf("Position invalide ou segment introuvable\n");
        return NULL;
    }

    return handler->memory[segment->start + pos];
}


// Allocation des variables de données dans le CPU
void allocate_data_variables(CPU *cpu, Instruction** data_instructions, int data_count) {

    int tailleNec = 0;
    int cpt;
	int *valeur;
	int index = cpu->memory_handler->free_list->start;
	int debut;
	int longueur;
	char dest[256];
	
    //Calcul de la taille nécessaire pour le segment DS
	for(int i = 0;i<data_count;i++){
		cpt = 0;
		for(int j = 0;data_instructions[i]->operand2[j] != '\0';j++){
			if(data_instructions[i]->operand2[j] == ','){
				cpt++;
			}
		}
		cpt++;
		tailleNec+=cpt;
	}
	
	//Insertion du segment de données DS
	int verif = create_segment(cpu->memory_handler,"DS",cpu->memory_handler->free_list->start,tailleNec);
	if(verif == 1){
		printf("Operation impossible, insertion du segment de données echouée\n");
		return;
	}

	//Insertion des élements dans le segments DS
	for(int ii = 0;ii<data_count;ii++){
		debut = 0;
		longueur = 0;
		for(int jj = 0;data_instructions[ii]->operand2[jj] != '\0';jj++){
			if(data_instructions[ii]->operand2[jj] == ','){

                //Extraction de la chaine de caractère a inserer
				strncpy(dest,data_instructions[ii]->operand2+debut,longueur);
				dest[longueur] = '\0';
				valeur = malloc(sizeof(int));
				*valeur = atoi(dest);
				cpu->memory_handler->memory[index] = valeur;
				index++;
				debut = jj+1;
				longueur = 0;
			}
			else{
				longueur++;
			}
			if(index == cpu->memory_handler->total_size){
				printf("Memoire pleine\n");
				return;
			}
		}

        //Insertion du dernier element de la liste d'elements
		strncpy(dest,data_instructions[ii]->operand2+debut,longueur);
		dest[longueur] = '\0';
		valeur = malloc(sizeof(int));
		*valeur = atoi(dest);
		cpu->memory_handler->memory[index] = valeur;
		index++;
		if(index == cpu->memory_handler->total_size){
			printf("Memoire pleine\n");
			return;
		}
	}
}


// Affichage du segment de données
void print_data_segment(CPU *cpu){
	Segment *ds = (Segment*)hashmap_get(cpu->memory_handler->allocated,"DS");
	if(ds == NULL){
		printf("Pas de segment trouvé\n");
		return;
	}
	for(int i = ds->start;i< (ds->start+ds->size) ;i++){
		if(cpu->memory_handler->memory[i] != NULL){
			printf("%d ",*(int*)cpu->memory_handler->memory[i]);
		}
		else{
			printf("NULL ");
		}
	}
	printf("\n");
}
	
