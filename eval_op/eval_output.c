#include "eval_output.h"
#include "eval.h"
#include <stdio.h>

static void output_list(Value *val) {
    int i;

    printf(" : list = [");
    switch (val->kind) {
        case VAL_LIST_INT:
            for (i = 0; i < val->data.list.size; i++) {
                if (i != 0)
                    printf(", ");
                printf("%d", ((int*) val->data.list.elements)[i]);
            }
            break;
        case VAL_LIST_DOUBLE:
            for (i = 0; i < val->data.list.size; i++) {
                if (i != 0)
                    printf(", ");
                printf("%f", ((double*) val->data.list.elements)[i]);
            }
            break;
        case VAL_LIST_BOOLEAN:
            for (i = 0; i < val->data.list.size; i++) {
                if (i != 0)
                    printf(", ");
                printf("%s", (((int*) val->data.list.elements)[i] ? "true" : "false"));
            }
            break;
        default:
            break;
    }
    printf("]\n");
}

static void output_val(Value *val) {
    switch (val->kind) {
        case VAL_INT:      printf("* : int = %d\n", val->data.i);                             break;
        case VAL_DOUBLE:   printf("* : double = %f\n", val->data.d);                          break;
        case VAL_BOOLEAN:  printf("* : bool = %s\n", (val->data.boolean ? "true" : "false")); break;
        case VAL_LIST_DOUBLE: 
        case VAL_LIST_BOOLEAN:
        case VAL_LIST_INT: printf("*"); output_list(val);                                     break;
        default:                                                                              break;
    }
}

static void output_id(char *name, Value *val) {
    switch (val->kind) {
        case VAL_INT:      printf("%s : int = %d\n", name, val->data.i);                             break;
        case VAL_DOUBLE:   printf("%s : double = %f\n", name, val->data.d);                          break;
        case VAL_BOOLEAN:  printf("%s : bool = %s\n", name, (val->data.boolean ? "true" : "false")); break;
        case VAL_LIST_DOUBLE: 
        case VAL_LIST_BOOLEAN:
        case VAL_LIST_INT: printf("%s", name); output_list(val);                                     break;
        default:                                                                                     break;
    }
}

void result_output(ASTNode *a, Env *env) { 

    switch (a->kind) {

        case NODE_NUM:
        case NODE_DECIMAL:
        case NODE_BOOLEAN:
        case NODE_LIST:    
        case NODE_SYSFUNC:
        case NODE_BINOP:
        case NODE_BASICOP:
            output_val(&a->value); 
            break;
        case NODE_ID:
            output_id(a->data.id.name, &a->value);
            break;
        case NODE_ASSIGN:
            output_id(a->data.assign.id, &a->value);
            break;

        default:
            break;
    }
}
