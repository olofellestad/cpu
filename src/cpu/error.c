#include "cpu.h"

#include <stdarg.h>
#include <stdio.h>

void error(char *fmt, ...)
{
	fprintf(stderr, "\e[31merror:\e[m ");

	va_list args;
	va_start(args, fmt);
	vfprintf(stderr, fmt, args);
	va_end(args);
}
