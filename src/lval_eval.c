#include <string.h>

#include "panic.h"

#include "lval.h"
#include "lval_eval.h"

lval_t*
lval_eval_add(lval_t* v)
{
        if (v->cell[1]->type != LVAL_NUM)
        {
                lval_destroy(v);
                return lval_create_err("Can only add numbers!");
        }
        long r = v->cell[1]->num;

        for (int i = 2; i < v->cell_count; i++)
        {
                if (v->cell[i]->type != LVAL_NUM)
                {
                        lval_destroy(v);
                        return lval_create_err("Can only add numbers!");
                }
                r += v->cell[i]->num;
        }

        lval_destroy(v);
        return lval_create_num(r);
}

lval_t*
lval_eval_sub(lval_t* v)
{
        if (v->cell[1]->type != LVAL_NUM)
        {
                lval_destroy(v);
                return lval_create_err("Can only subtract numbers!");
        }
        long r = v->cell[1]->num;

        if (v->cell_count == 2)
        {
                lval_destroy(v);
                return lval_create_num(0 - r);
        }


        for (int i = 2; i < v->cell_count; i++)
        {
                if (v->cell[i]->type != LVAL_NUM)
                {
                        lval_destroy(v);
                        return lval_create_err("Can only subtract numbers!");
                }
                r -= v->cell[i]->num;
        }

        lval_destroy(v);
        return lval_create_num(r);
}

lval_t*
lval_eval_mul(lval_t* v)
{
        if (v->cell[1]->type != LVAL_NUM)
        {
                lval_destroy(v);
                return lval_create_err("Can only multiply numbers!");
        }
        long r = v->cell[1]->num;

        for (int i = 2; i < v->cell_count; i++)
        {
                if (v->cell[i]->type != LVAL_NUM)
                {
                        lval_destroy(v);
                        return lval_create_err("Can only multiply numbers!");
                }
                r *= v->cell[i]->num;
        }

        lval_destroy(v);
        return lval_create_num(r);
}

lval_t*
lval_eval_div(lval_t* v)
{
        if (v->cell[1]->type != LVAL_NUM)
        {
                lval_destroy(v);
                return lval_create_err("Can only divide numbers!");
        }
        long r = v->cell[1]->num;

        for (int i = 2; i < v->cell_count; i++)
        {
                if (v->cell[i]->type != LVAL_NUM)
                {
                        lval_destroy(v);
                        return lval_create_err("Can only divide numbers!");
                }
                if (v->cell[i]->num == 0) {
                        lval_destroy(v);
                        return lval_create_err("Division by zero!");
                }
                r /= v->cell[i]->num;
        }

        lval_destroy(v);
        return lval_create_num(r);
}

/**
 * @param v an sexpr with count >= 2
 *
 * @return a qexpr with the first cell removed
 */
lval_t*
lval_eval_list(lval_t* v)
{
        if (v->cell_count < 2)
        {
                lval_destroy(v);
                return lval_create_err("List must have at least one argument!");
        }

        lval_erase_cell(v, 0);
        v->type = LVAL_QEXPR;
        return v;
}

/**
 * @param v a 2 cell sexpr with 1 qexpr as an arg
 *
 * @return a qexpr with only the first element from arg
 */
lval_t*
lval_eval_head(lval_t* v)
{
        if (v->cell_count != 2)
        {
                lval_destroy(v);
                return lval_create_err("Function 'head' only takes one argument!");
        }

        if (v->cell[1]->type != LVAL_QEXPR)
        {
                lval_destroy(v);
                return lval_create_err("Function 'head' arg must be a Q-Expression!");
        }

        if (v->cell[1]->cell_count < 1)
        {
                lval_destroy(v);
                return lval_create_err("Function 'head' arg cannot be empty!");
        }

        lval_t* r = lval_take_cell(v, 1);
        lval_destroy(v);
        while (r->cell_count > 1) lval_erase_cell(r, r->cell_count - 1);

        return r;
}

/**
 * @param v a 2 cell sexpr with 1 qexpr as an arg
 *
 * @return the qexpr from arg with the first cell removed
 */
lval_t*
lval_eval_tail(lval_t* v)
{
        if (v->cell_count != 2)
        {
                lval_destroy(v);
                return lval_create_err("Function 'tail' only takes one argument!");
        }

        if (v->cell[1]->type != LVAL_QEXPR)
        {
                lval_destroy(v);
                return lval_create_err("Function 'tail' arg must be a q-expression!");
        }

        if (v->cell[1]->cell_count < 1)
        {
                lval_destroy(v);
                return lval_create_err("Function 'tail' arg cannot be empty!");
        }

        lval_t* r = lval_take_cell(v, 1);
        lval_destroy(v);
        lval_erase_cell(r, 0);

        return r;
}

/**
 * @param v a sexpr with more than one qexpr as args
 *
 * @return a qexper made by joining all the args
 */
lval_t*
lval_eval_join(lval_t* v)
{
        if (v->cell_count < 2)
        {
                lval_destroy(v);
                return lval_create_err("Function 'join' takes at least one argument!");
        }

        for (int i = 1; i < v->cell_count; i += 1)
        {
                if (v->cell[i]->type != LVAL_QEXPR) {
                        lval_destroy(v);
                        return lval_create_err("Function 'join' only takes q-expressions as arguments!");
                }
        }

        return NULL;
}

lval_t*
lval_eval_sym(lval_t* v)
{
        if (v->cell_count < 2) panic();
        lval_t* r = NULL;

        if (strcmp(v->cell[0]->chars, "+") == 0) r = lval_eval_add(v);
        else if (strcmp(v->cell[0]->chars, "-") == 0) r = lval_eval_sub(v);
        else if (strcmp(v->cell[0]->chars, "*") == 0) r = lval_eval_mul(v);
        else if (strcmp(v->cell[0]->chars, "/") == 0) r = lval_eval_div(v);
        else if (strcmp(v->cell[0]->chars, "list") == 0) r = lval_eval_list(v);
        else if (strcmp(v->cell[0]->chars, "head") == 0) r = lval_eval_head(v);
        else if (strcmp(v->cell[0]->chars, "tail") == 0) r = lval_eval_tail(v);

        if (r == NULL) panic();

        return r;
}

lval_t*
lval_eval_sexpr(lval_t* v)
{
        // Propogate the error.
        if (v->type == LVAL_ERR) return v;

        // Return empty s-expressions.
        if (v->cell_count == 0) return v;

        // Return unit s-expressions if they contain a number.
        if (v->cell_count == 1)
        {
                if (v->cell[0]->type == LVAL_NUM) return v;
                lval_destroy(v);
                return lval_create_err("Unit s-expressions must contain number!");
        }

        // Check if s-expression begins with an operation.
        if (v->cell[0]->type != LVAL_SYM)
        {
                lval_destroy(v);
                return lval_create_err("S-Expression should begin with symbol!");
        }

        // Evaluate the remaining expressions in the s-expression.
        for (int i = 1; i < v->cell_count; i += 1)
        {
                v->cell[i] = lval_eval_expr(v->cell[i]);

                if (v->cell[i]->type == LVAL_ERR)
                {
                        lval_t* w = lval_create_err(v->cell[i]->chars);
                        lval_destroy(v);
                        return w;
                }
        }

        // Now we should have (sym num ...) which we can eval and return.
        return lval_eval_sym(v);
}

lval_t*
lval_eval_expr(lval_t* v)
{
        switch(v->type)
        {
                case LVAL_ERR:
                        return v;

                case LVAL_NUM:
                        return v;

                case LVAL_SYM:
                        lval_destroy(v);
                        return lval_create_err("Symbols only start s-expressions!");

                case LVAL_SEXPR:
                        return lval_eval_sexpr(v);

                case LVAL_QEXPR:
                        return v;
        }

        panic();
        return NULL;
}







