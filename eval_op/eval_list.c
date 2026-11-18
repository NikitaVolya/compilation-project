#include "eval_list.h"
#include "eval.h"
#include <stdlib.h>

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
