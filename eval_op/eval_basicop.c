#include "eval_basicop.h"
#include "eval.h"
#include <string.h>
#include "eval_list.h"

static void eval_basicop_plus(ASTNode *a, Env *env) {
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

static void eval_basicop_minus(ASTNode *a, Env *env) {
    ASTNode *c;
    int rep_i;
    double rep_d;

    c = a->data.basicop.args;

    if        (type_equal(a->type, type_int)) {
        rep_i = c->value.data.i;
        c = c->next;

        if (c == NULL)
            rep_i = -rep_i;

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

        if (c == NULL)
            rep_d = -rep_d;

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

static void eval_basicop_mult(ASTNode *a, Env *env) {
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

static void eval_basicop_and(ASTNode *a, Env *env) {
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

static void eval_basicop_or(ASTNode *a, Env *env) {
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
