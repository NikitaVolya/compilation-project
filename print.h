#include"sym_table.h"
#include"environment.h"

#define ID_HEADER "Identifiant"
#define FORMAT_HEADER "Format"
#define ALIAS_HEADER "Alias"
#define TYPE_HEADER "Type"
#define VALUE_HEADER "Valeur"

#define VALUE_BUFFER_SIZE 4096

enum {
    COL_NAME,
    COL_FORMAT,
    COL_ALIAS,
    COL_TYPE,
    COL_VALUE,
    COL_COUNT
};


void print_table(SymTable *t, Env *env);