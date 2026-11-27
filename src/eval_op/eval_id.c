#include "eval_id.h"

void eval_id(ASTNode *a, Env *env) {
    Value *v;

    v = env_lookup(env, a->data.id.alias);
    if (v != NULL) {
        a->value = copy_value(v);
    }
}