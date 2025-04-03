#include "as.h"

#include <stdlib.h>
#include <stdarg.h>
#include <string.h>
#include <stdio.h>

static void println(char *src, int line, int col, int tab, char *toksrc, int toklen)
{
    char *ln = toksrc;
    for (; ln != src; ln--) {
        if (*(ln - 1) == '\n')
            break;
    }

    char *eol = strchr(ln, '\n');
    int len = (eol != NULL)
        ? eol - ln
        : strlen(ln);

    fprintf(stderr, "%.*s\n", len, ln);
    for (int i = 0; i < tab; i++) {
        fputc('\t', stderr);
    }

    for (int i = 0; i < col - (toklen - 3); i++) {
        fputc(' ', stderr);
    }

    fprintf(stderr, "\e[92m^");
    for (int i = 0; i < toklen - 1; i++) {
        fputc('~', stderr);
    }

    fprintf(stderr, "\e[m\n"); 
}

static void verror_at(char *file, char *src, int line, int col, int tab, char *toksrc, int toklen, char *fmt, va_list args)
{
    fprintf(stderr, "%s:%i:%i: \e[91merror:\e[37m ", file, line, col); 
    vfprintf(stderr, fmt, args);
    fprintf(stderr, "\e[m\n");

    println(src, line, col, tab, toksrc, toklen);
}

void error_at(char *file, char *src, int line, int col, int tab, char *toksrc, int toklen, char *fmt, ...)
{
    va_list args;
    va_start(args, fmt);
    verror_at(file, 
        src, line, col, tab,
        toksrc, toklen,
        fmt, args);
    va_end(args);

    exit(EXIT_FAILURE);
}

static void vwarn_at(char *file, char *src, int line, int col, int tab, char *toksrc, int toklen, char *fmt, va_list args)
{
    fprintf(stderr, "%s:%i:%i: \e[95mwarning:\e[37m ", file, line, col); 
    vfprintf(stderr, fmt, args);
    fprintf(stderr, "\e[m\n");

    println(src, line, col, tab, toksrc, toklen);
}

void warn_at(char *file, char *src, int line, int col, int tab, char *toksrc, int toklen, char *fmt, ...)
{
    va_list args;
    va_start(args, fmt);
    vwarn_at(file, 
        src, line, col, tab, 
        toksrc, toklen,
        fmt, args);
    va_end(args);
}