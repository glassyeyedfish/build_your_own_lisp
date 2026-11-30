#ifndef LVAL_EVAL_H
#define LVAL_EVAL_H

#include "lval.h"

lval_t* lval_eval_add(lval_t* v);
lval_t* lval_eval_sub(lval_t* v);
lval_t* lval_eval_mul(lval_t* v);
lval_t* lval_eval_div(lval_t* v);
lval_t* lval_eval_list(lval_t* v);
lval_t* lval_eval_head(lval_t* v);
lval_t* lval_eval_tail(lval_t* v);

lval_t* lval_eval_sym(lval_t* v);
lval_t* lval_eval_sexpr(lval_t* v);
lval_t* lval_eval_expr(lval_t* v);

#endif
