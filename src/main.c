#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>

#include <limits.h>
#include <string.h>

#include "panic.h"
#include "my_readline.h"

#include "mpc.h"







int 
main(void)
{
        // Set up readline.
        readline_t* my_rl = my_rl_create("<- ", 80);

        // Set up the parser.
        mpc_parser_t* num_parser = mpc_new("num");
        mpc_parser_t* sym_parser = mpc_new("sym");
        mpc_parser_t* sexpr_parser = mpc_new("sexpr");
        mpc_parser_t* qexpr_parser = mpc_new("qexpr");
        mpc_parser_t* expr_parser = mpc_new("expr");

        mpca_lang(MPCA_LANG_DEFAULT,
"\
num   : /-?[0-9]+/ ;\
sym   : '+' | '-' | '*' | '/' | \"list\" | \"head\" | \"tail\" ;\
sexpr : '(' <expr>* ')' ;\
qexpr : '{' <expr>* '}' ;\
expr  : <num> | <sym> | <sexpr> | <qexpr> ;\
",
                num_parser,
                sym_parser,
                sexpr_parser,
                qexpr_parser,
                expr_parser
        );

        // Begin the REPL
        puts("");
        puts("Welcome to your own Lisp!");
        puts("Press CTRL+D to exit.");
        puts("---\n");

        while (true)
        {
                // READ
                char* input_buffer = my_rl_readline(my_rl);
                if (!input_buffer)
                {
                        printf("\n");
                        break;
                }

                // EVALUATE
                mpc_result_t r;
                if (!mpc_parse("<stdin>", input_buffer, expr_parser, &r))
                {
                        printf("-> ");
                        mpc_err_print(r.error);
                        printf("\n");

                        mpc_err_delete(r.error);
                        continue;
                }

                lval_t* v = lval_build_expr_from_ast((mpc_ast_t*) r.output);
                v = lval_eval_expr(v);

                // PRINT
                printf("-> ");
                lval_print(v);
                printf("\n");
                // mpc_ast_print(r.output);
                printf("\n");

                lval_destroy(v);
                mpc_ast_delete(r.output);
        }

        // Clean up, clean up, everybody everywhere!
        mpc_cleanup(5, 
                num_parser, 
                sym_parser, 
                sexpr_parser,
                qexpr_parser,
                expr_parser 
        );
        my_rl_destroy(my_rl);

        return EXIT_SUCCESS;
}
