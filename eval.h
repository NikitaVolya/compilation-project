#ifndef EVAL_H
#define EVAL_H

#include<stdlib.h>
#include<stdio.h>
#include<math.h>

#include"ast.h"
#include"environment.h"






void eval(ASTNode *a, Env *env);

void result_output(ASTNode *a, Env *env);


#endif /* EVAL_H */