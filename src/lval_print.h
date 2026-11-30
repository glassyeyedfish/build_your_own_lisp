#ifndef LVAL_PRINT_H
#define LVAL_PRINT_H

#include "lval.h"

void lval_print_err(lval_t* v);
void lval_print_num(lval_t* v);
void lval_print_sym(lval_t* v);
void lval_print_cells(lval_t* v);
void lval_print_expr(lval_t* v);
void lval_print(lval_t* v);

#endif
