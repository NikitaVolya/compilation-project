#include "eval_literals.h"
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
