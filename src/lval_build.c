#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>

#include <limits.h>
#include <string.h>

#include "panic.h"
#include "my_readline.h"

#include "mpc.h"







lval_t*
lval_build_num_from_ast(mpc_ast_t* t)
{
        // num   : /-?[0-9]+/ ;
        lval_t* v = lval_create_num(atol(t->contents));
        return v;
}

lval_t*
lval_build_sym_from_ast(mpc_ast_t* t)
{
        // sym   : '+' | '-' | '*' | '/' ;
        return lval_create_sym(t->contents);
}

lval_t*
lval_internal_build_expr_list(mpc_ast_t* t, lval_t* v)
{
        // If the sexpr contains 0 expression, we're done.
        if (t->children_num <= 2) return v;

        for (int i = 1; i < (t->children_num - 1); i += 1)
        {
                lval_t* new_cell = lval_build_expr_from_ast(t->children[i]);
                if (new_cell == NULL) panic();
                lval_insert_cell(v, new_cell);
        }

        return v;
}

lval_t*
lval_build_sexpr_from_ast(mpc_ast_t* t)
{
        // sexpr : '(' <expr>* ')' ;
        lval_t* v = lval_create_sexpr();
        lval_internal_build_expr_list(t, v);
        return v;
}

lval_t*
lval_build_qexpr_from_ast(mpc_ast_t* t)
{
        // qexpr : '{' <expr>* '}' ;
        lval_t* v = lval_create_qexpr();
        lval_internal_build_expr_list(t, v);
        return v;
}

lval_t*
lval_build_expr_from_ast(mpc_ast_t* t)
{
        // expr  : <num> | <sym> | <sexpr> ;
        if (strstr(t->tag, "num")) return lval_build_num_from_ast(t);
        if (strstr(t->tag, "sym")) return lval_build_sym_from_ast(t);
        if (strstr(t->tag, "sexpr")) return lval_build_sexpr_from_ast(t);
        if (strstr(t->tag, "qexpr")) return lval_build_qexpr_from_ast(t);

        // Sometimes the first level of the AST is nested inside an empty
        // node. To fix this we'll just try to go one level deeper any time
        // we find a expr.
        //
        // This is a dumb solution, but hopefully it works and we just
        // uh... don't worry about it? Haw haw haw...
        return lval_build_expr_from_ast(t->children[0]);
}







