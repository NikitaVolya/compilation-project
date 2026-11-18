#ifndef EVAL_ID_H
#define EVAL_ID_H

#include "eval.h"
#include "ast.h"
#include "environment.h"
#include "typecheck.h"

void eval_id(ASTNode *a, Env *env);

#endif /* EVAL_ID_H */
