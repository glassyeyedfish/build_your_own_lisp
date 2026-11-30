// ============================================================================
//      
//      cli.h
//      A basic library to read input from the console.
//
// ============================================================================

#ifndef CLI_H
#define CLI_H

#define MY_READLINE_HISTORY_CAP_INIT 256

typedef struct cli_t {
        char*   prompt;
        int     buf_size;
        int     history_len;
        int     history_cap;
        char**  history;
} cli_t;

cli_t* cli_create(char* prompt, int buf_size);
void cli_destroy(cli_t* r);
char* cli_read_line(cli_t* r);

#endif
