#include "eval_assigne.h"

void eval_assigne(ASTNode *a, Env *env) {
    int alias;

    ASTNode *e = a->data.assign.e;

    alias = a->data.assign.alias;
    eval(e, env);

    if (!type_equal(a->data.assign.type, type_void)) {
        if        (type_equal(a->data.assign.type, e->type)) {
            // DO NOTHING
        } else if (type_equal(a->data.assign.type, type_int) &&
                   type_equal(e->type, type_boolean)) {
            value_boolean_to_int(&e->value);
        } else if (type_equal(a->data.assign.type, type_boolean) &&
                   type_equal(e->type, type_int)) {
            value_int_to_boolean(&e->value);
        } else if (type_equal(a->data.assign.type, type_double) &&
                   type_equal(e->type, type_int)) {
            value_int_to_double(&e->value);
        } else if (type_equal(a->data.assign.type, type_int) &&
                   type_equal(e->type, type_double)) {
            value_double_to_int(&e->value);
        }
    }

    if (env_lookup(env, alias)) {
        env_set(env, alias, copy_value(&e->value));
    } else {
        env_declare(env, alias, copy_value(&e->value));
    }

    a->value = copy_value(&e->value);
}
