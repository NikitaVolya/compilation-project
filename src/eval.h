/**
 * @file eval.h
 * @brief Main interface for AST evaluation.
 *
 * Provides the entry point for evaluating abstract syntax tree
 * nodes within a runtime execution environment.
 */

#ifndef EVAL_H
#define EVAL_H

#include "ast.h"
#include "environment.h"

/**
 * @brief Evaluates an abstract syntax tree node.
 *
 * Dispatches the node to the appropriate evaluation function
 * according to its kind. Supports literals, lists, operators,
 * system functions, identifiers and assignments.
 *
 * @param a AST node to evaluate.
 * @param env Current execution environment.
 *
 * @pre a must not be NULL.
 * @pre env must reference a valid execution environment.
 *
 * @note Unsupported node kinds are silently ignored.
 */
void eval(ASTNode *a, Env *env);


void result_output(ASTNode *root, Env *env);

#endif /* EVAL_H */