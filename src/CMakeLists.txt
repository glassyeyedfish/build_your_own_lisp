cmake_minimum_required(VERSION 3.10)
project(lisp C)

add_compile_options(-std=c99 -Wall -Wpedantic -Wextra -Werror -g)
# add_compile_options(-std=c99 -w -g)

add_executable(
        ${PROJECT_NAME}
        lval.c
        lval_build.c
        lval_eval.c
        lval_print.c
        main.c
        mpc.c
        my_readline.c
        panic.c
)

target_include_directories(${PROJECT_NAME} PRIVATE include)

target_link_libraries(${PROJECT_NAME}
        readline
        m
)
