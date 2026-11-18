#ifndef EVAL_LIST_H
#define EVAL_LIST_H

#include "ast.h"
#include "environment.h"

void eval_list(ASTNode *a, Env *env);
void create_sized_concat_list(ASTNode *a);

#endif /* EVAL_LIST_H */
