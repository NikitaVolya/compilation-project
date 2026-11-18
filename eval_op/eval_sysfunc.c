#include "eval_sysfunc.h"
#include "eval.h"
#include <string.h>
#include <math.h>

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
