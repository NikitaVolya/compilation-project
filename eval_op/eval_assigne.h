#ifndef EVAL_ASSIGNE_H
#define EVAL_ASSIGNE_H

#include "eval.h"
#include "ast.h"
#include "environment.h"
#include "typecheck.h"

void eval_assigne(ASTNode *a, Env *env);

#endif /* EVAL_ASSIGNE_H */
