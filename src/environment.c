#include "environment.h"


Variable* create_variable(int alias, Value value, Variable *next) {
    Variable *rep;

    if ((rep = (Variable*) malloc(sizeof(Variable))) == NULL) {
        fprintf(stderr, "Error while memory allocation\n");
        exit(EXIT_FAILURE);
    }

    rep->alias = alias;
    rep->value = value;
    rep->next = next;

    return rep;
}

void free_variable(Variable *var) {

    switch (var->value.kind) {
        case VAL_LIST_INT:
        case VAL_LIST_BOOLEAN:
        case VAL_LIST_DOUBLE:
            free(var->value.data.list.elements);
            break;
        default:
            break;
    }

    if (var->next != NULL) {
        free_variable(var->next);
    }
    free(var);
}

Value copy_value(Value *v) {
    Value rep;
    int i;

    rep.kind = v->kind;

    switch (v->kind) {
        case VAL_INT:
            rep.data.i = v->data.i;
            break;
        case VAL_DOUBLE:
            rep.data.d = v->data.d;
            break;
        case VAL_BOOLEAN:
            rep.data.boolean = v->data.boolean;
            break;
        case VAL_LIST_INT:
            rep.data.list.size = v->data.list.size;
            rep.data.list.elements = malloc(sizeof(int) * v->data.list.size);
            for (i = 0; i < rep.data.list.size; i++)
                VALUE_TAB_INT(rep, i) = VALUE_TAB_INT((*v), i);
            break;
        case VAL_LIST_DOUBLE:
            rep.data.list.size = v->data.list.size;
            rep.data.list.elements = malloc(sizeof(double) * v->data.list.size);
            for (i = 0; i < rep.data.list.size; i++)
                VALUE_TAB_DOUBLE(rep, i) = VALUE_TAB_DOUBLE((*v), i);
            break;
        case VAL_LIST_BOOLEAN:
            rep.data.list.size = v->data.list.size;
            rep.data.list.elements = malloc(sizeof(int) * v->data.list.size);
            for (i = 0; i < rep.data.list.size; i++)
                VALUE_TAB_BOOLEAN(rep, i) = VALUE_TAB_BOOLEAN((*v), i);
            break;
        case VAL_VOID:
            break;
        default:
            break;
    }

    return rep;
}

void value_int_to_double(Value *v) {
    int value_i;

    value_i = v->data.i;
    v->kind = VAL_DOUBLE;
    v->data.d = (double) value_i;
}

void value_double_to_int(Value *v) {
    double value_d;

    value_d = v->data.d;
    v->kind = VAL_INT;
    v->data.i = (int) value_d;
}

void value_boolean_to_int(Value *v) {
    v->kind = VAL_INT;
    v->data.boolean = (v->data.i ? 1 : 0);
}

void value_int_to_boolean(Value *v) {
    v->kind = VAL_BOOLEAN;
    v->data.i = v->data.boolean;
}

void value_list_i_to_list_d(Value *v) {
    double *new_elements;
    int i;

    if ((new_elements = malloc(sizeof(double) * v->data.list.size)) == NULL) {
        fprintf(stderr, "Error while memory allocation\n");
        exit(EXIT_FAILURE);
    }

    for (i = 0; i < v->data.list.size; i++)
        new_elements[i] = (double) VALUE_TAB_INT((*v), i);

    free(v->data.list.elements);
    v->data.list.elements = new_elements;
    v->kind = VAL_LIST_DOUBLE;
}


Env* create_env(Env *parent) {
    Env *rep;

    if ((rep = (Env*) malloc(sizeof(Env))) == NULL) {
        fprintf(stderr, "Error while memory allocation\n");
        exit(EXIT_FAILURE);
    }

    rep->variables = NULL;
    rep->parent = parent;

    return rep;
}

void destroy_env(Env *env) {
    if (env->variables != NULL) {
        free_variable(env->variables);
    }

    free(env);
}

void env_declare(Env *env, int alias, Value v) {
    Variable *var = create_variable(alias, v, env->variables);

    env->variables = var;
}


Value* env_lookup(Env *env, int alias) {
    Variable *c = env->variables;

    while (c != NULL && c->alias != alias) {
        c = c->next;
    }

    if (c == NULL) {
        return NULL;
    } else {
        return &c->value;
    }
}

void env_set(Env *env, int alias, Value v) {
    Variable *c = env->variables;

    while (c != NULL && c->alias != alias) {
        c = c->next;
    }

    if (c != NULL) {
        if (c->value.kind == VAL_LIST_BOOLEAN ||
            c->value.kind == VAL_LIST_INT ||
            c->value.kind == VAL_LIST_DOUBLE)
            free(c->value.data.list.elements);
        c->value = v;
    }
}

void env_remove(Env *env, int alias) {
    Variable *to_remove, *c;

    if (env->variables->alias == alias) {
        to_remove = env->variables;

        env->variables = to_remove->next;
        to_remove->next = NULL;
    } else {
        to_remove = NULL;
        c = env->variables;

        while (c != NULL && to_remove == NULL) {
            if (c->next != NULL &&
                c->next->alias == alias) {
                to_remove = c->next;
            } else {
                c = c->next;
            }
        }
        
        if (to_remove != NULL) {
            c->next = to_remove->next;
            to_remove->next = NULL;
        }
    }

    if (to_remove != NULL)
        free_variable(to_remove);
}