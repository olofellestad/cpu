#include "as.h"

#include <stdlib.h>
#include <stdio.h>
#include <string.h>
#include <ctype.h>

static bool isident(char c)
{
	return c && !isspace(c) && c != ':' && c != ',';
}

static void lexer_read_file(struct lexer *lexer, char *filename)
{
	FILE *file = fopen(filename, "r");
	if (file) {
		lexer->file = filename;

		fseek(file, 0, SEEK_END);
		size_t size = ftell(file);
		rewind(file);

		lexer->src = malloc(size + 1);
		fread(lexer->src, 1, size, file);
		lexer->src[size] = '\0';
		fclose(file);
	}
}

static char lexer_curr(struct lexer *lexer)
{
	return lexer->src[lexer->i];
}

static char lexer_next(struct lexer *lexer)
{
	lexer->col++;
	return lexer->src[++lexer->i];
}

static char lexer_prev(struct lexer *lexer)
{
	lexer->col--;
	return lexer->src[--lexer->i];
}

static char lexer_skip(struct lexer *lexer, int n)
{
	lexer->col += n;
	return lexer->src[lexer->i += n];
}

static bool lexer_match(struct lexer *lexer, char *s)
{
    char *p = &lexer->src[lexer->i];
    char *q = strstr(p, s);
    return q && (q == p);
}

static struct token *new_token(struct lexer *lexer, int type, char *src, int len)
{
    struct token *tok = calloc(1, sizeof(*tok));
    tok->type = type;
    tok->src = src;
    tok->len = len;
    tok->file = lexer->file;
    tok->lsrc = lexer->src;
    tok->line = lexer->line;
    tok->col = lexer->col;
    tok->tab = lexer->tab;
    tok->next = NULL;
    return tok;
}

static bool lexer_int(struct lexer *lexer, u8 *value)
{
	char *start = &lexer->src[lexer->i];
	char *end;

	int ivalue = strtoul(start, &end, 0);
	if (start != end) {
		int len = end - start;
		for (int i = 0; i < len; i++) {
			lexer_next(lexer);
		}

		*value = ivalue;
		return true;
	}

	return false;
}

static struct token *lexer_address(struct lexer *lexer)
{
	char *start = &lexer->src[lexer->i];

	lexer_next(lexer);
	u8 value = 0;
	if (!lexer_int(lexer, &value)) {
		return NULL;
	}

	int n = &lexer->src[lexer->i] - start;

	struct token *tok = new_token(lexer, TK_ADDRESS, start, n);
	tok->val = value;
	return tok;
}

static struct token *lexer_value(struct lexer *lexer)
{
	char *start = &lexer->src[lexer->i];

	lexer_next(lexer);
	u8 value = 0;
	if (!lexer_int(lexer, &value)) {
		return NULL;
	}

	int n = &lexer->src[lexer->i] - start;

	struct token *tok = new_token(lexer, TK_VALUE, start, n);
	tok->val = value;
	return tok;
}

static struct token *lexer_symbol(struct lexer *lexer)
{
	char *start = &lexer->src[lexer->i];
	lexer_next(lexer);

	return new_token(lexer, TK_SYMBOL, start, 1);
}

static struct token *lexer_string(struct lexer *lexer)
{
	lexer_next(lexer);

	char *start = &lexer->src[lexer->i];
	while (lexer_curr(lexer) != '"') {
		if (!lexer_curr(lexer) || lexer_curr(lexer) == '\n') {
            char *end = &lexer->src[lexer->i];
            struct token *tok = new_token(lexer, TK_STRING, start, end - start);
            error(tok, "missing closing '\"'");
            return tok;
        }

		lexer_next(lexer);
	}

	int n = &lexer->src[lexer->i] - start;
	lexer_next(lexer);

	return new_token(lexer, TK_STRING, start, n);
}

static struct token *lexer_char(struct lexer *lexer)
{
	lexer_next(lexer);

	char *start = &lexer->src[lexer->i];
	while (lexer_curr(lexer) != '\'') {
		if (!lexer_curr(lexer) || lexer_curr(lexer) == '\n') {
            char *end = &lexer->src[lexer->i];
            struct token *tok = new_token(lexer, TK_STRING, start, end - start);
            error(tok, "missing closing '''");
            return tok;
        }

		lexer_next(lexer);
	}

	int n = &lexer->src[lexer->i] - start;
	lexer_next(lexer);

	struct token *tok = new_token(lexer, TK_CHAR, start, n);
	tok->val = start[0];
	return tok;
}

static int lexer_is_instr(struct lexer *lexer, char *start, int len)
{
	static char *instr[] = {
		"nul", "mov", "mvi", "mvs",
		"peek", "poke",
		"neg", "add", "sub", "mul", "imul",
		"div", "idiv", "mod", "imod",
		"not", "and", "or", "xor", "shl", "shr",
		"jmp", "je", "jne", "jl", "jle", "jg", "jge",
		"call", "ret", "sys", "off"
	};

	for (int i = 0; i < sizeof(instr) / sizeof(*instr); i++) {
		if (strncmp(start, instr[i], len) == 0) {
			return TK_INSTR;
		}
	}

	return TK_LABEL;
}

static struct token *lexer_ident(struct lexer *lexer)
{
	char *start = &lexer->src[lexer->i];
	while (lexer_curr(lexer) && isident(lexer_curr(lexer))) {
		lexer_next(lexer);
	}

	int n = &lexer->src[lexer->i] - start;

	int type = lexer_is_instr(lexer, start, n);
	return new_token(lexer, type, start, n);
}

struct token *lexer_run(struct lexer *lexer, char *filename)
{
	lexer_read_file(lexer, filename);
	lexer->line = 1;
	lexer->col = 1;
	lexer->tab = 0;
	lexer->i = 0;

	struct token head = {};
	struct token *tok = &head;

	for (;;) {
		while (isspace(lexer_curr(lexer))) {
			if (lexer_match(lexer, "\r\n")) {
				lexer->line = 1;
				lexer->col = 1;
				lexer->tab = 0;
				lexer_next(lexer);
			}
			else if (lexer_curr(lexer) == '\n') {
				lexer->line = 1;
				lexer->col = 1;
				lexer->tab = 0;
			}
			else if (lexer_curr(lexer) == '\t') {
				lexer->tab++;
				lexer->col -= 5;
			}

			lexer_next(lexer);
			if (lexer_curr(lexer) == ';') {
				while (lexer_curr(lexer)
					&& lexer_curr(lexer) != '\n') {
					lexer_next(lexer);
				}
			}
		}

		if (lexer_curr(lexer) == '\0') {
			break;
		}

		if (lexer_curr(lexer) == '%') {
			struct token *new = lexer_address(lexer);
			if (new != NULL) {
				tok = tok->next = new;
				continue;
			} else {
				warn(tok, "expected address");
			}
		}

		if (lexer_curr(lexer) == '$') {
			struct token *new = lexer_value(lexer);
			if (new != NULL) {
				tok = tok->next = new;
				continue;
			} else {
				warn(tok, "expected value");
			}
		}

		if (lexer_curr(lexer) == ','
		 || lexer_curr(lexer) == ':') {
			struct token *new = lexer_symbol(lexer);
			tok = tok->next = new;
			continue;
		}

		if (lexer_curr(lexer) == '"') {
			struct token *new = lexer_string(lexer);
			tok = tok->next = new;
			continue;
		}

		if (lexer_curr(lexer) == '\'') {
			struct token *new = lexer_char(lexer);
			tok = tok->next = new;
			continue;
		}
		
		struct token *new = lexer_ident(lexer);
		if (new != NULL) {
			tok = tok->next = new;
			continue;
		}

		warn(tok, "unexpected symbol!");
		lexer_next(lexer);
	}

	return head.next;
}

void lexer_cleanup(struct lexer *lexer, struct token *tok)
{
	free(lexer->src);

	while (tok) {
		struct token *next = tok->next;
		free(tok);
		tok = next;
	}
}