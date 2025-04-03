#pragma once

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>

#define error(tok, fmt, ...)	\
	error_at(tok->file, tok->lsrc, tok->line, tok->col, tok->tab, tok->src, tok->len, fmt, ##__VA_ARGS__)

#define warn(tok, fmt, ...)	\
	warn_at(tok->file, tok->lsrc, tok->line, tok->col, tok->tab, tok->src, tok->len, fmt, ##__VA_ARGS__)

#define U8_MAX	UINT8_MAX
#define U16_MAX	UINT16_MAX
#define U32_MAX	UINT32_MAX
#define U64_MAX	UINT64_MAX

#define I8_MAX	INT8_MAX
#define I16_MAX	INT16_MAX
#define I32_MAX	INT32_MAX
#define I64_MAX	INT64_MAX

typedef uint8_t		u8;
typedef uint16_t	u16;
typedef uint32_t	u32;
typedef uint64_t	u64;

typedef int8_t		i8;	
typedef int16_t		i16;
typedef int32_t		i32;
typedef int64_t		i64;

typedef float		f32;
typedef double		f64;

/*		error		*/
void error_at(char *file,
			  char *src,
			  int line,
			  int col,
			  int tab,
			  char *toksrc,
			  int toklen,
			  char *fmt, 
			  ...);

void warn_at(char *file,
			 char *src,
			 int line,
			 int col,
			 int tab,
			 char *toksrc,
			 int toklen,
			 char *fmt, 
			 ...);

/*		lexer		*/
enum token_type
{
	TK_INSTR,
	TK_LABEL,
	TK_ADDRESS,
	TK_VALUE,
	TK_STRING,
	TK_CHAR,
	TK_SYMBOL,
};

struct token
{
	struct token *next;
	int type;

	char *file;
	char *lsrc;
	int line;
	int col;
	int tab;

	char *src;
	int len;
	u8 val;
};

struct lexer
{
	char *file;
	int line;
	int col;
	int tab;

	char *src;
	int i;
};

struct token *lexer_run(struct lexer *lexer, char *filename);

void lexer_cleanup(struct lexer *lexer, struct token *tok);

/*		parser		*/
struct label
{
	struct label *next;
	struct token *tok;
	u8 index;
};

struct string
{
	struct string *next;
	struct token *tok;
	u8 index;
};

struct instr
{
	struct instr *next;
	struct token *label;
	u8 code;
	u8 arg1;
	u8 arg2;
	u8 arg3;
};

struct parser
{
	struct string *strings;
	struct label *labels;
	struct instr *instrs;

	u8 entry;
	u8 index;
	u8 sindex;
};

void parser_run(struct parser *parser, struct token *tok);

void parser_cleanup(struct parser *parser);
