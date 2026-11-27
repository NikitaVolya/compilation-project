#ifndef ENVIRONMENT_H
#define ENVIRONMENT_H

#include<stdlib.h>
#include<stdio.h>

#define LIST_LEN value.data.list.size
#define LIST_TAB value.data.list.elements

#define VALUE_TAB_INT(v, i)      ((int*) v.data.list.elements)[i] 
#define VALUE_TAB_BOOLEAN(v, i)  ((int*) v.data.list.elements)[i] 
#define VALUE_TAB_DOUBLE(v, i)   ((double*) v.data.list.elements)[i]  

#define LIST_TAB_INT(a, i)      ((int*) a->LIST_TAB)[i]  
#define LIST_TAB_BOOLEAN(a, i)  ((int*) a->LIST_TAB)[i]  
#define LIST_TABLE_DOUBLE(a, i) ((double*) a->LIST_TAB)[i]  


typedef enum {
    VAL_INT,
    VAL_DOUBLE,
    VAL_BOOLEAN,
    VAL_VOID,
    VAL_LIST_INT,
    VAL_LIST_DOUBLE,
    VAL_LIST_BOOLEAN
} ValueKind;


typedef struct Value {
    ValueKind kind;
    union {
        int i;
        double d;
        int boolean;
        struct {
            int size;
            void* elements;
        } list;
    } data;
} Value;


typedef struct Variable {
    int alias;
    Value value;
    struct Variable* next;
} Variable;


typedef struct Env {
    Variable *variables;
    struct Env *parent;
} Env;

Value copy_value(Value *v);
void value_int_to_double(Value *v);
void value_double_to_int(Value *v);
void value_boolean_to_int(Value *v);
void value_int_to_boolean(Value *v);
void value_list_i_to_list_d(Value *v);

Env* create_env(Env *parent);
void destroy_env(Env *env);

void env_declare(Env *env, int alias, Value v);
Value* env_lookup(Env *env, int alias);

void env_set(Env *env, int alias, Value v);
void env_remove(Env *env, int alias);

#endif /* ENVIRONMENT_H */