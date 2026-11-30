#ifndef LVAL_H
#define LVAL_H

typedef enum lval_type_t { LVAL_ERR, LVAL_NUM, LVAL_SYM, LVAL_SEXPR, LVAL_QEXPR } lval_type_t;

typedef struct lval_t lval_t;

struct lval_t {
        lval_type_t     type;
        char*           chars;
        long            num;
        int             cell_count;
        lval_t**        cell;
};

lval_t* lval_create_err(char* err);
lval_t* lval_create_num(long num);
lval_t* lval_create_sym(char* sym);
lval_t* lval_create_sexpr(void);
lval_t* lval_create_qexpr(void);
void lval_destroy(lval_t* v);

void lval_insert_cell(lval_t* v, lval_t* new_cell);
lval_t* lval_take_cell(lval_t* v, int i);
void lval_erase_cell(lval_t* v, int i);
#endif
