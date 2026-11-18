#include "eval_assigne.h"

void eval_assigne(ASTNode *a, Env *env) {
    int alias;

    ASTNode *e = a->data.assign.e;

    alias = a->data.assign.alias;
    eval(e, env);

    if (env_lookup(env, alias)) {
        env_set(env, alias, copy_value(&e->value));
    } else {
        env_declare(env, alias, copy_value(&e->value));
    }

    a->value = copy_value(&e->value);
}
