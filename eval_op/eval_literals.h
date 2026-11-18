#ifndef EVAL_LITERALS_H
#define EVAL_LITERALS_H

#include "ast.h"
#include "environment.h"

void eval_num(ASTNode *a, Env *env);
void eval_decimal(ASTNode *a, Env *env);
void eval_boolean(ASTNode *a, Env *env);

#endif /* EVAL_LITERALS_H */
