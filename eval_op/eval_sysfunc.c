#include "eval_sysfunc.h"
#include "eval.h"
#include <string.h>
#include <math.h>

void eval_sysfunc_sum(ASTNode *a) {
    ASTNode *arg;
    int rep_i, i, size;
    double rep_d;

    arg = a->data.sysfunc.arg;
    size = arg->LIST_LEN;
    
    rep_i = 0;
    rep_d = 0;

    switch (arg->value.kind) {
        case VAL_LIST_INT:
            for (i = 0; i < size; i++) {
                rep_i += VALUE_TAB_INT(arg->value, i);
            }
            a->value.kind = VAL_INT;
            a->value.data.i = rep_i;
            break;
        case VAL_LIST_DOUBLE:
            for (i = 0; i < size; i++) {
                rep_d += VALUE_TAB_DOUBLE(arg->value, i);
            }
            a->value.kind = VAL_DOUBLE;
            a->value.data.d = rep_d;
            break;
            break;
        case VAL_LIST_BOOLEAN:
            for (i = 0; i < size; i++) {
                rep_i += VALUE_TAB_BOOLEAN(arg->value, i);
            }
            a->value.kind = VAL_INT;
            a->value.data.i = rep_i;
            break;
        default:
            break;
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
    } else if (!strcmp(func_name, "sum")) {
        eval_sysfunc_sum(a);
    }
}
