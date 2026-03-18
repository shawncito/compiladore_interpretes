#include "symbols.h"
#include <stdio.h>
#include <stdlib.h>
#include "string.h"
SymbolEntry* root_table= NULL;

SymbolEntry* create_entry(char* name){
    //Asignar en memoria el nodo
    SymbolEntry *node =  (SymbolEntry*) malloc(sizeof(SymbolEntry));

    node->data_type  = TYPE_INT;
    node->i_value    = 0;
    node->d_value    = 0.0;
    node->c_value    = '\0';
    node->b_value    = 0;
    node->s_value    = NULL;  /* sin string asignado aun */
    node->identifier = strdup(name);

    printf("Entry created: %s",name);

    return node;
}

/* Libera la memoria de una entrada del simbolo.
   Solo strings alocados en el heap necesitan free(). */
void free_entry(SymbolEntry *entry){
    if(entry == NULL) return;

    if(entry->s_value != NULL){
        /* char *s = strdup("...") -> Heap (internal) -> needs free() */
        free(entry->s_value);
        entry->s_value = NULL;
    }

    free(entry->identifier);
    free(entry);
}
