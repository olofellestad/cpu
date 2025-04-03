#pragma once

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>

#ifndef NDEBUG
#	define dbg(fmt, ...) printf(fmt, ##__VA_ARGS__)
#else
#	define dbg(fmt, ...)
#endif

#define fail(fmt, ...)\
	do {\
		error(fmt, ##__VA_ARGS__);\
		exit(EXIT_FAILURE);\
	} while (0)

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
void error(char *fmt, ...);

/*		exe			*/
struct exe
{
	u8 entry;
	u8 *source;
	u8 *code;
	u8 *data;
};

bool exe_open(struct exe *exe, char *filename);

void exe_close(struct exe *exe);

/*		cpu			*/
struct cpu
{
	u8 mem[0x100];
	u8 ip;
	u8 bp;
	u8 sp;
};

void cpu_run(struct cpu *cpu, struct exe *exe);

void cpu_dump_mem(struct cpu *cpu);

/*		opcode		*/
enum opcode
{
	OP_NUL	= 0x00,	// nul
	OP_MOV	= 0x01,	// mov %m1, %m2
	OP_MVI	= 0x02,	// mvi %m1, $v1
	OP_MVS	= 0x03, // mvs %m1, $v1
	OP_PEEK	= 0x04, // peek %m1, %m2
	OP_POKE	= 0x05, // poke %m1, %m2
	OP_NEG	= 0x06, // neg %m1, %m2
	OP_ADD	= 0x07, // add %m1, %m2, %m3
	OP_SUB	= 0x08, // sub %m1, %m2, %m3
	OP_MUL	= 0x09, // mul %m1, %m2, %m3
	OP_IMUL	= 0x0A, // imul %m1, %m2, %m3
	OP_DIV	= 0x0B, // div %m1, %m2, %m3
	OP_IDIV	= 0x0C, // idiv %m1, %m2, %m3
	OP_MOD	= 0x0D, // mod %m1, %m2, %m3
	OP_IMOD	= 0x0E, // imod %m1, %m2, %m3
	OP_NOT	= 0x0F, // not %m1, %m2
	OP_AND	= 0x10, // and %m1, %m2, %m3
	OP_OR	= 0x11, // or %m1, %m2, %m3
	OP_XOR	= 0x12, // xor %m1, %m2, %m3
	OP_SHL	= 0x13, // shl %m1, %m2, %m3
	OP_SHR	= 0x14, // shr %m1, %m2, %m3
	OP_JMP	= 0x15, // jmp $v1
	OP_JE	= 0x16, // je %m1, $v1
	OP_JNE	= 0x17, // jne %m1, $v1
	OP_JL	= 0x18, // jl %m1, $v1
	OP_JLE	= 0x19, // jle %m1, $v1
	OP_JG	= 0x1A, // jg %m1, $v1
	OP_JGE	= 0x1B, // jge %m1, $v1
	OP_CALL	= 0x1C, // call $v1
	OP_RET	= 0x1D, // ret
	OP_SYS	= 0x1E, // sys $v1
	OP_OFF	= 0x1F, // off $v1
	OP_MAX,
};

typedef void(*cpu_op_t)(struct cpu*, struct exe*);

extern cpu_op_t cpu_ops[OP_MAX];

/*		sys			*/
enum syscall
{
	SYS_WRITE	= 0x00,
	SYS_MAX,
};

typedef void(*cpu_sys_t)(struct cpu*);

extern cpu_sys_t cpu_sys[SYS_MAX];