#include "eval.h"



void eval_num(ASTNode *a, Env *env) {
    Value val;

    val.kind = VAL_INT;
    val.data.i = a->data.num;

    a->value = val;
}

void eval_decimal(ASTNode *a, Env *env) {
    Value val;

    val.kind = VAL_DOUBLE;
    val.data.d = a->data.decimal;

    a->value = val;
}

void eval_boolean(ASTNode *a, Env *env) {
    Value val;

    val.kind = VAL_BOOLEAN;
    val.data.boolean = a->data.boolean;

    a->value = val;
}

void eval_list(ASTNode *a, Env *env) {
    int elements_count, i;
    ASTNode *c;

    c = a->data.list.elements;
    elements_count = 0;

    while (c != NULL) {
        eval(c, env);
        c = c->next;
        elements_count++;
    }

    a->LIST_LEN = elements_count;

    if (type_equal(a->type, type_list_int)) {
        a->value.kind = VAL_LIST_INT;
        a->LIST_TAB = malloc(sizeof(int) * elements_count);

        c = a->data.list.elements;
        for (i = 0; c != NULL; i++) {
            if (c->value.kind == VAL_INT)
                LIST_TAB_INT(a, i) = c->value.data.i;
            else if (c->value.kind == VAL_BOOLEAN)
                LIST_TAB_BOOLEAN(a, i) = c->value.data.boolean;
            c = c->next;
        }

    } else if (type_equal(a->type, type_list_boolean)) {
        a->value.kind = VAL_LIST_BOOLEAN;
        a->LIST_TAB = malloc(sizeof(int) * elements_count);

        c = a->data.list.elements;
        for (i = 0; c != NULL; i++) {
            LIST_TAB_BOOLEAN(a, i) = c->value.data.boolean;
            c = c->next;
        }

    } else if (type_equal(a->type, type_list_double)) {
        a->value.kind = VAL_LIST_DOUBLE;
        a->LIST_TAB = malloc(sizeof(double) * elements_count);

        c = a->data.list.elements;
        for (i = 0; c != NULL; i++) {
            if (c->value.kind == VAL_INT)
                LIST_TABLE_DOUBLE(a, i) = (double) c->value.data.i;
            else if (c->value.kind == VAL_DOUBLE)
                LIST_TABLE_DOUBLE(a, i) = c->value.data.d;

            c = c->next;
        }
    }

}

void create_sized_concat_list(ASTNode *a) {
    ASTNode *c;
    int size = 0;

    c = a->data.basicop.args;
    while (c != NULL) {
        size += c->LIST_LEN;
        c = c->next;
    }

    a->LIST_LEN = size;

    if      (type_equal(a->type, type_list_int))
        a->LIST_TAB = malloc(sizeof(int) * size);
    else if (type_equal(a->type, type_list_double))
        a->LIST_TAB = malloc(sizeof(double) * size);
    else if (type_equal(a->type, type_list_boolean))
        a->LIST_TAB = malloc(sizeof(int) * size);
}


void eval_basicop_plus(ASTNode *a, Env *env) {
    ASTNode *c;
    int rep_i, i, j;
    double rep_d;

    c = a->data.basicop.args;

    if (type_equal(a->type, type_int)) {
        rep_i = 0;

        while (c != NULL) {

            if (c->value.kind == VAL_INT) {
                rep_i += c->value.data.i;
            } else if (c->value.kind == VAL_BOOLEAN) {
                rep_i += c->value.data.boolean;
            }

            c = c->next;
        }

        a->value.kind = VAL_INT;
        a->value.data.i = rep_i;
    } else if (type_equal(a->type, type_double)) {
        rep_d = 0;

        while (c != NULL) {

            if (c->value.kind == VAL_INT) {
                rep_d += c->value.data.i;
            } else if (c->value.kind == VAL_DOUBLE) {
                rep_d += c->value.data.d;
            }

            c = c->next;
        }

        a->value.kind = VAL_DOUBLE;
        a->value.data.d = rep_d;

    } else if (type_equal(a->type, type_list_boolean)) {
        create_sized_concat_list(a);
        a->value.kind = VAL_LIST_BOOLEAN;

        j = 0;
        while (c != NULL) {

            for (i = 0; i < c->LIST_LEN; i++) {
                LIST_TAB_BOOLEAN(a, j) = LIST_TAB_BOOLEAN(c, i);
                j++;
            }

            c = c->next;
        }
    
    } else if (type_equal(a->type, type_list_int)) {
        create_sized_concat_list(a);
        a->value.kind = VAL_LIST_INT;

        j = 0;
        while (c != NULL) {

            for (i = 0; i < c->LIST_LEN; i++) {
                LIST_TAB_INT(a, j) = LIST_TAB_INT(c, i);
                j++;
            }

            c = c->next;
        }

    } else if (type_equal(a->type, type_list_double)) {
        create_sized_concat_list(a);
        a->value.kind = VAL_LIST_DOUBLE;

        j = 0;
        while (c != NULL) {

            for (i = 0; i < c->LIST_LEN; i++) {
                if      (c->value.kind == VAL_LIST_DOUBLE)
                    LIST_TABLE_DOUBLE(a, j) = LIST_TABLE_DOUBLE(c, i);
                else if (c->value.kind == VAL_LIST_INT)
                    LIST_TABLE_DOUBLE(a, j) = (double) LIST_TAB_INT(c, i);
                j++;
            }

            c = c->next;
        }
    }
}

void eval_basicop_minus(ASTNode *a, Env *env) {
    ASTNode *c;
    int rep_i;
    double rep_d;

    c = a->data.basicop.args;

    if        (type_equal(a->type, type_int)) {
        rep_i = c->value.data.i;
        c = c->next;

        while (c != NULL) {
            rep_i -= c->value.data.i;
            c = c->next;
        }

        a->value.kind = VAL_INT;
        a->value.data.i = rep_i;
    } else if (type_equal(a->type, type_double)) {

        if (c->value.kind == VAL_INT)
            rep_d = (double) c->value.data.i;
        else if (c->value.kind == VAL_DOUBLE)
            rep_d = c->value.data.d;
        c = c->next;

        while (c != NULL) {

            if (c->value.kind == VAL_INT)
                rep_d -= (double) c->value.data.i;
            else if (c->value.kind == VAL_DOUBLE)
                rep_d -= c->value.data.d;

            c = c->next;
        }

        a->value.kind = VAL_DOUBLE;
        a->value.data.d = rep_d;
    }
}

void eval_basicop_mult(ASTNode *a, Env *env) {
    ASTNode *c;
    int rep_i;
    double rep_d;

    c = a->data.basicop.args;

    if        (type_equal(a->type, type_int)) {
        rep_i = 1;
        c = c->next;

        while (c != NULL) {
            rep_i -= c->value.data.i;
            c = c->next;
        }

        a->value.kind = VAL_INT;
        a->value.data.i = rep_i;
    } else if (type_equal(a->type, type_double)) {
        rep_d = 1;

        while (c != NULL) {

            if (c->value.kind == VAL_INT)
                rep_d *= (double) c->value.data.i;
            else if (c->value.kind == VAL_DOUBLE)
                rep_d *= c->value.data.d;

            c = c->next;
        }

        a->value.kind = VAL_DOUBLE;
        a->value.data.d = rep_d;
    }
}

void eval_basicop_and(ASTNode *a, Env *env) {
    ASTNode *c;
    int rep;

    c = a->data.basicop.args;

    rep = c->value.data.boolean;
    c = c->next;

    while (c != NULL) {
        rep = rep && c->value.data.i;
        c = c->next;
    }

    a->value.kind = VAL_BOOLEAN;
    a->value.data.boolean = rep;
}

void eval_basicop_or(ASTNode *a, Env *env) {
    ASTNode *c;
    int rep;

    c = a->data.basicop.args;

    rep = c->value.data.boolean;
    c = c->next;

    while (c != NULL) {
        rep = rep || c->value.data.i;
        c = c->next;
    }

    a->value.kind = VAL_BOOLEAN;
    a->value.data.boolean = rep;
}

void eval_basicop(ASTNode *a, Env *env) {
    ASTNode *c;

    c = a->data.basicop.args;
    while (c != NULL) {
        eval(c, env);
        c = c->next;
    }

    if        (!strcmp(a->data.basicop.op, "+")) {
        eval_basicop_plus(a, env);
    } else if (!strcmp(a->data.basicop.op, "-")) {
        eval_basicop_minus(a, env);
    } else if (!strcmp(a->data.basicop.op, "*")) {
        eval_basicop_mult(a, env);
    } else if (!strcmp(a->data.basicop.op, "and")) {
        eval_basicop_and(a, env);
    } else if (!strcmp(a->data.basicop.op, "or")) {
        eval_basicop_or(a, env);
    } else if (!strcmp(a->data.basicop.op, "sum")) {
        // TO DO
    }
}

void eval_sysfunc(ASTNode *a, Env *env) {
    ASTNode *arg;
    double arg_d;
    
    const char *func_name = a->data.sysfunc.name;

    arg = a->data.sysfunc.arg;
    eval(arg, env);

    if (arg->value.kind == VAL_DOUBLE) {
        arg_d = arg->value.data.d;
        a->value.kind = VAL_DOUBLE;
    } else if (arg->value.kind == VAL_INT) {
        arg_d = (double) arg->value.data.i;
        a->value.kind = VAL_DOUBLE;
    } else if (arg->value.kind == VAL_LIST_INT ||
               arg->value.kind == VAL_LIST_DOUBLE ||
               arg->value.kind == VAL_LIST_BOOLEAN) {
        a->value.kind = VAL_INT;
    } else if (arg->value.kind == VAL_BOOLEAN) {
        a->value.kind = VAL_BOOLEAN;
    }

    if        (!strcmp(func_name, "exp")) {
        a->value.data.d = exp(arg_d);
    } else if (!strcmp(func_name, "log")) {
        a->value.data.d = log(arg_d);
    } else if (!strcmp(func_name, "cos")) {
        a->value.data.d = cos(arg_d);
    } else if (!strcmp(func_name, "sin")) {
        a->value.data.d = sin(arg_d);
    } else if (!strcmp(func_name, "sqrt")) {
        a->value.data.d = sqrt(arg_d);
    } else if (!strcmp(func_name, "not")) {
        a->value.data.boolean = !arg->value.data.boolean;
    } else if (!strcmp(func_name, "len")) {
        a->value.data.i = arg->LIST_LEN;
    }
}

void eval_binop(ASTNode *a, Env *env) {
    ASTNode *l, *r;
    const char *op;
    int rep_i;

    op = a->data.binop.op;

    l = a->data.binop.g;
    r = a->data.binop.d;

    eval(l, env);
    eval(r, env);

    if (!type_equal(a->type, l->type)) {
        if (type_equal(l->type, type_int)) {
            l->type = type_double;
            value_int_to_double(&l->value);
        } else if (type_equal(l->type, type_list_int)) {
            l->type = type_list_double;
            value_list_i_to_list_d(&l->value);
        }
    }

    
}

void eval(ASTNode *a, Env *env) {


    switch (a->kind) {

        case NODE_NUM:     eval_num(a, env);     break;
        case NODE_DECIMAL: eval_decimal(a, env); break;
        case NODE_BOOLEAN: eval_boolean(a, env); break;
        case NODE_LIST:    eval_list(a, env);    break;
        case NODE_BASICOP: eval_basicop(a, env); break;
        case NODE_SYSFUNC: eval_sysfunc(a, env); break;
        case NODE_BINOP:   eval_binop(a, env);   break;

        default:
            break;
    }


}



void output_list(Value *val) {
    int i;

    printf("* : list = [");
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

void output_val(Value *val) {
    switch (val->kind) {
        case VAL_INT:      printf("* : int = %d\n", val->data.i);                             break;
        case VAL_DOUBLE:   printf("* : double = %f\n", val->data.d);                          break;
        case VAL_BOOLEAN:  printf("* : bool = %s\n", (val->data.boolean ? "true" : "false")); break;
        case VAL_LIST_DOUBLE: 
        case VAL_LIST_BOOLEAN:
        case VAL_LIST_INT: output_list(val);                                                  break;
        default:                                                                              break;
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

        default:
            break;
    }
}