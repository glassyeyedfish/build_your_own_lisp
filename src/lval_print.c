#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>

#include <limits.h>
#include <string.h>

#include "panic.h"
#include "my_readline.h"

#include "mpc.h"







void
lval_print_err(lval_t* v)
{
        printf("[ERR]: %s", v->chars);
}

void
lval_print_num(lval_t* v)
{
        printf("%ld", v->num);
}

void
lval_print_sym(lval_t* v)
{
        printf("%s", v->chars);
}

void
lval_print_cells(lval_t* v)
{
        for (int i = 0; i < v->cell_count; i += 1)
        {
                if (i != 0) printf(" ");
                lval_print_expr(v->cell[i]);
        }
}

void
lval_print_expr(lval_t* v)
{
        switch (v->type)
        {
                case LVAL_ERR:
                        panic();
                        break;

                case LVAL_NUM:
                        lval_print_num(v);
                        break;

                case LVAL_SYM:
                        lval_print_sym(v);
                        break;

                case LVAL_SEXPR:
                        printf("(");
                        lval_print_cells(v);
                        printf(")");
                        break;

                case LVAL_QEXPR:
                        printf("{");
                        lval_print_cells(v);
                        printf("}");
                        break;
        }
}

void
lval_print(lval_t* v)
{
        switch(v->type)
        {
                case LVAL_ERR:
                        lval_print_err(v);
                        break;

                case LVAL_NUM:
                case LVAL_SYM:
                case LVAL_SEXPR:
                case LVAL_QEXPR:
                        lval_print_expr(v);
                        break;

        }
}







