#ifndef SYMBOLS_H
#define SYMBOLS_H

typedef  enum {
    TYPE_INT,
    TYPE_DOUBLE,
    TYPE_CHAR,
    TYPE_BOOL,
    TYPE_STRING
} DataType;

typedef struct SymbolEntry {
   DataType data_type;
   int      i_value;
   double   d_value;
   char     c_value;
   int      b_value;   /* boolean: 1 = true, 0 = false */
   char    *s_value;   /* string: heap-allocated con strdup -> necesita free() */
   char    *identifier;
} SymbolEntry;

//Prototipos
SymbolEntry* create_entry(char *name);
void         free_entry(SymbolEntry *entry);


#endif // SYMBOLS_H
