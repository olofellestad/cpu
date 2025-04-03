#include "as.h"

#include <stdlib.h>
#include <string.h>
#include <stdio.h>

static struct label *new_label(struct parser *parser, struct token *tok)
{
    struct label *lbl = calloc(1, sizeof(*lbl));
    lbl->next = NULL;
    lbl->tok = tok;
    lbl->index = parser->index;
    return lbl;
}

static struct string *new_string(struct parser *parser, struct token *tok)
{
    struct string *str = calloc(1, sizeof(*str));
    str->next = NULL;
    str->tok = tok;
    str->index = parser->sindex;
    parser->sindex += tok->len;
    return str;
}

static struct instr *new_instr(struct parser *parser, u8 code)
{
    struct instr *ins = calloc(1, sizeof(*ins));
    ins->next = NULL;
    ins->label = NULL;
    ins->code = code;
    ins->arg1 = 0;
    ins->arg2 = 0;
    ins->arg3 = 0;
    return ins;
}

static struct label *get_label(struct parser *parser, struct token *tok)
{
	for (struct label *l = parser->labels; l; l = l->next) {
		if (l->tok->len == tok->len
		 && strncmp(l->tok->src, tok->src, tok->len) == 0) {
		 	return l;
		}
	}

	return NULL;
}

static struct token *parser_label(struct parser *parser, struct token *tok)
{
	struct label *lbl = new_label(parser, tok);
	struct label *next = parser->labels;
	parser->labels = lbl;
	parser->labels->next = next;
	if (tok->next->type == TK_SYMBOL && tok->next->src[0] == ':') {
		tok = tok->next;
	}

	if (strncmp(lbl->tok->src, "main", lbl->tok->len) == 0) {
		parser->entry = lbl->index;
	}

	return tok->next;
}

static u8 get_string(struct parser *parser, struct token *tok)
{
	for (struct string *s = parser->strings; s; s = s->next) {
		if (s->tok->len == tok->len
		 && strncmp(s->tok->src, tok->src, tok->len) == 0) {
		 	return s->index;
		}
	}

	struct string *str = new_string(parser, tok);
	struct string *next = parser->strings;
	parser->strings = str;
	parser->strings->next = next;
	return str->index;
}

static u8 get_instr(struct token *tok)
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
		if (strncmp(tok->src, instr[i], tok->len) == 0) {
			return i;
		}
	}

	return 0xFF;
}

static struct token *parser_mem(struct parser *parser, struct token *tok, u8 *val)
{
	if (tok->type == TK_SYMBOL && tok->src[0] == ',') {
		tok = tok->next;
	}

	if (tok->type == TK_ADDRESS) {
		*val = tok->val;
		return tok->next;
	}

	error(tok, "expected address!");
	return tok;
}

static struct token *parser_val(struct parser *parser, struct token *tok, u8 *val)
{
	if (tok->type == TK_SYMBOL && tok->src[0] == ',') {
		tok = tok->next;
	}

	if (tok->type == TK_VALUE || tok->type == TK_CHAR) {
		*val = tok->val;
		return tok->next;
	}

	if (tok->type == TK_STRING) {
		*val = get_string(parser, tok);
		return tok->next;
	}

	if (tok->type == TK_LABEL) {
		struct label *lbl = get_label(parser, tok);
		if (lbl == NULL) {
			error(tok, "unknown label!");
			return tok;
		}

		*val = lbl->index;
		return tok->next;
	}

	error(tok, "expected value!");
	return tok;
}

static struct token *parser_instr(struct parser *parser, struct instr **instr, struct token *tok)
{
	u8 code = get_instr(tok);
	if (code == 0xFF) {
		error(tok, "unknown instruction!");
		return tok->next;
	}

	// instr
	if (code == 0x00 || code == 0x1D) {
		*instr = (*instr)->next = new_instr(parser, code);
		parser->index++;
		return tok->next;
	}

	// instr $v1
	if (code == 0x15 || code == 0x1C
	 || code == 0x1E || code == 0x1F) {
		*instr = (*instr)->next = new_instr(parser, code);
		tok = tok->next;

		tok = parser_val(parser, tok, &(*instr)->arg1);
		parser->index += 2;
		return tok;
	}

	// instr %m1, $v1
	if ((code >= 0x02 && code <= 0x03)
	 || (code >= 0x16 && code <= 0x1B)) {
		*instr = (*instr)->next = new_instr(parser, code);
		tok = tok->next;

		tok = parser_mem(parser, tok, &(*instr)->arg1);
		tok = parser_val(parser, tok, &(*instr)->arg2);
		parser->index += 3;
		return tok;
	}

	// instr %m1, %m2
	if (code == 0x01 || code == 0x04
	 || code == 0x05 || code == 0x06
	 || code == 0x0F) {
		*instr = (*instr)->next = new_instr(parser, code);
		tok = tok->next;

		tok = parser_mem(parser, tok, &(*instr)->arg1);
		tok = parser_mem(parser, tok, &(*instr)->arg2);
		parser->index += 3;
		return tok;
	}

	// instr %m1, %m2, %m3
	if ((code >= 0x07 && code <= 0x0E)
	 || (code >= 0x10 && code <= 0x14)) {
		*instr = (*instr)->next = new_instr(parser, code);
		tok = tok->next;

		tok = parser_mem(parser, tok, &(*instr)->arg1);
		tok = parser_mem(parser, tok, &(*instr)->arg2);
		tok = parser_mem(parser, tok, &(*instr)->arg3);
		parser->index += 4;
		return tok;
	}

	return tok->next;
}

void parser_run(struct parser *parser, struct token *tok)
{
	parser->strings = NULL;
	parser->labels = NULL;
	parser->instrs = NULL;
	parser->index = 0;
	parser->sindex = 0;
	parser->entry = 0;

	struct instr head = {};
	struct instr *ins = &head;

	while (tok) {
		switch (tok->type) {
		case TK_INSTR:	tok = parser_instr(parser, &ins, tok);	break;
		case TK_LABEL:	tok = parser_label(parser, tok);		break;
		default: {
			error(tok, "unexpected token!");
			tok = tok->next;
		} break;
		}
	}

	parser->instrs = head.next;
}

void parser_cleanup(struct parser *parser)
{

}
