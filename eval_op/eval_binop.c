#include "eval_binop.h"


static void balance_types(ASTNode *l, ASTNode *r) {
    if (!type_equal(l->type, r->type)) {
        if        (type_equal(l->type, type_int)) {
            l->type = type_double;
            value_int_to_double(&l->value);
        } else if (type_equal(r->type, type_int)) {
            r->type = type_double;
            value_int_to_double(&r->value);
        } else if (type_equal(l->type, type_list_int)) {
            l->type = type_list_double;
            value_list_i_to_list_d(&l->value);
        } else if (type_equal(r->type, type_list_int)) {
            r->type = type_list_double;
            value_list_i_to_list_d(&r->value);
        }
    }
}

static int eval_binop_eqeq(ASTNode *l, ASTNode *r) {
    int rep, i;

    if        (type_equal(l->type, type_boolean)) {
        rep = l->value.data.boolean == r->value.data.boolean;
    } else if (type_equal(l->type, type_int)) {
        rep = l->value.data.i == r->value.data.i;
    } else if (type_equal(l->type, type_double)) {
        rep = l->value.data.d == r->value.data.d;
    } else if (is_list(l->type)) {
        if (l->value.data.list.size != r->value.data.list.size) {
            rep = 0;
        } else if (type_equal(l->type, type_list_boolean)) {
            rep = 1;
            for (i = 0; i < l->LIST_LEN && rep; i++) {
                if (LIST_TAB_BOOLEAN(l, i) != LIST_TAB_BOOLEAN(r, i)) {
                    rep = 0;
                }
            }
        } else if (type_equal(l->type, type_list_int)) {
            rep = 1;
            for (i = 0; i < l->LIST_LEN && rep; i++) {
                if (LIST_TAB_INT(l, i) != LIST_TAB_INT(r, i)) {
                    rep = 0;
                }
            }
        } else if (type_equal(l->type, type_list_double)) {
            rep = 1;
            for (i = 0; i < l->LIST_LEN && rep; i++) {
                if (LIST_TABLE_DOUBLE(l, i) != LIST_TABLE_DOUBLE(r, i)) {
                    rep = 0;
                }
            }
        }
    }

    return rep;
}

static int eval_binop_lt(ASTNode *l, ASTNode *r) {
    int rep;

    if        (type_equal(l->type, type_int)) {
        rep = l->value.data.i < r->value.data.i;
    } else if (type_equal(l->type, type_double)) {
        rep = l->value.data.d < r->value.data.d;
    }

    return rep;
}

static int eval_binop_gt(ASTNode *l, ASTNode *r) {
    int rep;

    if        (type_equal(l->type, type_int)) {
        rep = l->value.data.i > r->value.data.i;
    } else if (type_equal(l->type, type_double)) {
        rep = l->value.data.d > r->value.data.d;
    }

    return rep;
}


void eval_binop(ASTNode *a, Env *env) {
    ASTNode *l, *r;
    const char *op;

    op = a->data.binop.op;

    l = a->data.binop.g;
    r = a->data.binop.d;

    eval(l, env);
    eval(r, env);

    balance_types(l, r);
    
    if        (!strcmp(op, "==")) {
        a->value.kind = VAL_BOOLEAN;
        a->value.data.boolean = eval_binop_eqeq(l, r);
    } else if  (!strcmp(op, "==")) {
        a->value.kind = VAL_BOOLEAN;
        a->value.data.boolean = !eval_binop_eqeq(l, r);
    } else if (!strcmp(op, "<")) {
        a->value.kind = VAL_BOOLEAN;
        a->value.data.boolean = eval_binop_lt(l, r);
    } else if (!strcmp(op, "<=")) {
        a->value.kind = VAL_BOOLEAN;
        a->value.data.boolean = eval_binop_lt(l, r) || eval_binop_eqeq(l, r);
    } else if (!strcmp(op, ">")) {
        a->value.kind = VAL_BOOLEAN;
        a->value.data.boolean = eval_binop_gt(l, r);
    } else if (!strcmp(op, ">=")) {
        a->value.kind = VAL_BOOLEAN;
        a->value.data.boolean = eval_binop_gt(l, r) || eval_binop_eqeq(l, r);
    } else if (!strcmp(op, "^")) {
        if (type_equal(l->type, type_int)) {
            a->value.kind = VAL_INT;
            a->value.data.i = (int) pow((double) l->value.data.i, (double) r->value.data.i);
        } else if (type_equal(l->type, type_double)) {
            a->value.kind = VAL_DOUBLE;
            a->value.data.d = pow(l->value.data.d, r->value.data.d);
        }
    } else if (!strcmp(op, "/")) {
        if (type_equal(l->type, type_int)) {

            if (r->value.data.i != 0) {
                a->value.kind = VAL_INT;
                a->value.data.i = l->value.data.i / r->value.data.i;
            } else {
                report_error(
                    ERROR_SEMANTIC,
                    a->row,
                    a->col,
                    "Division par zéro"
                );
                a->value.kind = VAL_INT;
                a->value.data.i = 0;
            }

        } else if (type_equal(l->type, type_double)) {

            if (r->value.data.d != 0) {
                a->value.kind = VAL_DOUBLE;
                a->value.data.d = l->value.data.d / r->value.data.d;
            } else {
                report_error(
                    ERROR_SEMANTIC,
                    a->row,
                    a->col,
                    "Division par zéro"
                );
                a->value.kind = VAL_DOUBLE;
                a->value.data.d = 0;
            }
        }
    }
    
}
