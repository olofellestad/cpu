#include "as.h"

#include <stdio.h>

char *instr[] = {
	"nul", "mov", "mvi", "mvs",
	"peek", "poke",
	"neg", "add", "sub", "mul", "imul",
	"div", "idiv", "mod", "imod",
	"not", "and", "or", "xor", "shl", "shr",
	"jmp", "je", "jne", "jl", "jle", "jg", "jge",
	"call", "ret", "sys", "off"
};

static void write_to_exe(struct parser *parser, char *filename)
{
	FILE *file = fopen(filename, "wb");

	u32 magic = 0xAAAAAAAA;

	u8 code_size = parser->index;
	u8 data_size = parser->sindex;

	u8 size = code_size + data_size;
	u8 code = 0;
	u8 data = code_size;

	fwrite(&magic, 4, 1, file);
	fwrite(&size, 1, 1, file);
	fwrite(&code, 1, 1, file);
	fwrite(&data, 1, 1, file);
	fwrite(&parser->entry, 1, 1, file);

	for (struct instr *i = parser->instrs; i; i = i->next) {
		// printf("writing %s(", instr[i->code]);
		fwrite(&i->code, 1, 1, file);
		if (i->code != 0x00 && i->code != 0x1D) {
			// printf("%i", i->arg1);
			fwrite(&i->arg1, 1, 1, file);
		}

		if (i->code != 0x15 && i->code <= 0x1B) {
			// printf(", %i", i->arg2);
			fwrite(&i->arg2, 1, 1, file);
		}

		if ((i->code >= 0x07 && i->code <= 0x0E)
		 || (i->code >= 0x10 && i->code <= 0x14)) {
			// printf(", %i", i->arg3);
			fwrite(&i->arg3, 1, 1, file);
		}

		// printf(")\n");
	}

	for (struct string *s = parser->strings; s; s = s->next) {
		fwrite(s->tok->src, 1, s->tok->len, file);
	}

	fclose(file);
}

int main(int argc, char **argv)
{
	struct lexer lexer = {};
	struct parser parser = {};

	struct token *tok = lexer_run(&lexer, argv[1]);
	parser_run(&parser, tok);
	write_to_exe(&parser, "out");
	parser_cleanup(&parser);
	lexer_cleanup(&lexer, tok);
	return 0;
}