#include "eval.h"
#include "eval_op/eval_literals.h"
#include "eval_op/eval_list.h"
#include "eval_op/eval_basicop.h"
#include "eval_op/eval_binop.h"
#include "eval_op/eval_sysfunc.h"
#include "eval_op/eval_id.h"
#include "eval_op/eval_assigne.h"

void eval(ASTNode *a, Env *env) {


    switch (a->kind) {

        case NODE_NUM:     eval_num(a, env);     break;
        case NODE_DECIMAL: eval_decimal(a, env); break;
        case NODE_BOOLEAN: eval_boolean(a, env); break;
        case NODE_LIST:    eval_list(a, env);    break;
        case NODE_BASICOP: eval_basicop(a, env); break;
        case NODE_SYSFUNC: eval_sysfunc(a, env); break;
        case NODE_BINOP:   eval_binop(a, env);   break;
        case NODE_ID:      eval_id(a, env);      break;
        case NODE_ASSIGN:  eval_assigne(a, env); break;

        default:
            break;
    }


}
