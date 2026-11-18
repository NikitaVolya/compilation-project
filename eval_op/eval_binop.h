#ifndef EVAL_BINOP_H
#define EVAL_BINOP_H

#include "eval.h"
#include "ast.h"
#include "environment.h"
#include "typecheck.h"
#include "math.h"

void eval_binop(ASTNode *a, Env *env);

#endif /* EVAL_BINOP_H */
