// ============================================================================
//      
//      my_readline.c
//      A basic library to read input from the console.
//
// ============================================================================

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "my_readline.h"

readline_t* 
my_rl_create(char* prompt, int buf_size)
{
        readline_t* r = malloc(sizeof(readline_t));

        r->prompt = malloc(sizeof(char) * (strlen(prompt) + 1));
        strcpy(r->prompt, prompt);

        r->buf_size = buf_size;

        r->history_len = 0;
        r->history_cap = MY_READLINE_HISTORY_CAP_INIT;

        r->history = malloc(sizeof(char*) * r->history_cap);

        return r;
}

void 
my_rl_destroy(readline_t* r)
{
        for (int i = 0; i < r->history_len; i += 1)
        {
                free(r->history[i]);
        }
        free(r->history);
        free(r->prompt);
        free(r);
}

char* 
my_rl_readline(readline_t* r)
{
        if (r->history_len >= r->history_cap)
        {
                r->history_cap += MY_READLINE_HISTORY_CAP_INIT;
                r->history = realloc(r->history, sizeof(char*) * r->history_cap);
        }

        char* s = malloc(sizeof(char) * r->buf_size);

        fputs(r->prompt, stdout);
        if(fgets(s, r->buf_size, stdin) == NULL)
        {
                free(s);
                return NULL;
        }

        r->history[r->history_len] = s;
        r->history_len += 1;

        return s;
}
