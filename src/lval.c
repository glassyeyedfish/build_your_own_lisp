#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>

#include <limits.h>
#include <string.h>

#include "panic.h"
#include "my_readline.h"

#include "mpc.h"







typedef enum lval_type_t { LVAL_ERR, LVAL_NUM, LVAL_SYM, LVAL_SEXPR, LVAL_QEXPR } lval_type_t;

typedef struct lval_t lval_t;

struct lval_t {
        lval_type_t     type;
        char*           chars;
        long            num;
        int             cell_count;
        lval_t**        cell;
};

lval_t*
lval_create_err(char* err)
{
        lval_t* v = malloc(sizeof(lval_t));
        v->type = LVAL_ERR;
        v->chars = malloc(strlen(err) + 1);
        strcpy(v->chars, err);
        return v;
}

lval_t*
lval_create_num(long num)
{
        lval_t* v = malloc(sizeof(lval_t));
        v->type = LVAL_NUM;
        v->num = num;
        return v;
}

lval_t*
lval_create_sym(char* sym)
{

        lval_t* v = malloc(sizeof(lval_t));
        v->type = LVAL_SYM;
        v->chars = malloc(strlen(sym) + 1);
        strcpy(v->chars, sym);
        return v;
}

lval_t*
lval_create_sexpr(void)
{
        lval_t* v = malloc(sizeof(lval_t));
        v->type = LVAL_SEXPR;
        v->cell_count = 0;
        v->cell = NULL;
        return v;
}

lval_t*
lval_create_qexpr(void)
{
        lval_t* v = malloc(sizeof(lval_t));
        v->type = LVAL_QEXPR;
        v->cell_count = 0;
        v->cell = NULL;
        return v;
}

void
lval_destroy(lval_t* v)
{
        switch (v->type)
        {
                case LVAL_ERR:
                        free(v->chars);
                        break;

                case LVAL_NUM:
                        break;

                case LVAL_SYM:
                        free(v->chars);
                        break;

                case LVAL_SEXPR:
                case LVAL_QEXPR:
                        if (v->cell_count == 0) break;
                        for (int i = 0; i < v->cell_count; i += 1) lval_destroy(v->cell[i]);
                        free(v->cell);
                break;
        }

        free(v);
}







// ============================================================================
//      Lisp Value Modification Functions
// ============================================================================

void
lval_insert_cell(lval_t* v, lval_t* new_cell)
{
        v->cell_count += 1;
        v->cell = realloc(v->cell, sizeof(lval_t*) * v->cell_count);
        v->cell[v->cell_count - 1] = new_cell;
}

lval_t*
lval_take_cell(lval_t* v, int i)
{
        lval_t* r = v->cell[i];

        v->cell_count -= 1;
        memmove(&v->cell[i], &v->cell[i+1], sizeof(lval_t*) * (v->cell_count - i));
        v->cell = realloc(v->cell, sizeof(lval_t*) * v->cell_count);

        return r;
}

void
lval_erase_cell(lval_t* v, int i)
{
        lval_destroy(lval_take_cell(v, i));
}
