#ifndef LVAL_BUILD_H
#define LVAL_BUILD_H

#include "mpc.h"
#include "lval.h"

lval_t* lval_build_num_from_ast(mpc_ast_t* t);
lval_t* lval_build_sym_from_ast(mpc_ast_t* t);
lval_t* lval_build_sexpr_from_ast(mpc_ast_t* t);
lval_t* lval_build_qexpr_from_ast(mpc_ast_t* t);
lval_t* lval_build_expr_from_ast(mpc_ast_t* t);

#endif
