#include "cpu.h"

#include <stdlib.h>
#include <stdio.h>

static void cpu_op_nul(struct cpu *cpu, struct exe *exe);
static void cpu_op_mov(struct cpu *cpu, struct exe *exe);
static void cpu_op_mvi(struct cpu *cpu, struct exe *exe);
static void cpu_op_mvs(struct cpu *cpu, struct exe *exe);

static void cpu_op_peek(struct cpu *cpu, struct exe *exe);
static void cpu_op_poke(struct cpu *cpu, struct exe *exe);

static void cpu_op_neg(struct cpu *cpu, struct exe *exe);
static void cpu_op_add(struct cpu *cpu, struct exe *exe);
static void cpu_op_sub(struct cpu *cpu, struct exe *exe);
static void cpu_op_mul(struct cpu *cpu, struct exe *exe);
static void cpu_op_imul(struct cpu *cpu, struct exe *exe);
static void cpu_op_div(struct cpu *cpu, struct exe *exe);
static void cpu_op_idiv(struct cpu *cpu, struct exe *exe);
static void cpu_op_mod(struct cpu *cpu, struct exe *exe);
static void cpu_op_imod(struct cpu *cpu, struct exe *exe);

static void cpu_op_not(struct cpu *cpu, struct exe *exe);
static void cpu_op_and(struct cpu *cpu, struct exe *exe);
static void cpu_op_or(struct cpu *cpu, struct exe *exe);
static void cpu_op_xor(struct cpu *cpu, struct exe *exe);
static void cpu_op_shl(struct cpu *cpu, struct exe *exe);
static void cpu_op_shr(struct cpu *cpu, struct exe *exe);

static void cpu_op_jmp(struct cpu *cpu, struct exe *exe);
static void cpu_op_je(struct cpu *cpu, struct exe *exe);
static void cpu_op_jne(struct cpu *cpu, struct exe *exe);
static void cpu_op_jl(struct cpu *cpu, struct exe *exe);
static void cpu_op_jle(struct cpu *cpu, struct exe *exe);
static void cpu_op_jg(struct cpu *cpu, struct exe *exe);
static void cpu_op_jge(struct cpu *cpu, struct exe *exe);

static void cpu_op_call(struct cpu *cpu, struct exe *exe);
static void cpu_op_ret(struct cpu *cpu, struct exe *exe);
static void cpu_op_sys(struct cpu *cpu, struct exe *exe);

static void cpu_op_off(struct cpu *cpu, struct exe *exe);

cpu_op_t cpu_ops[OP_MAX] = {
	[OP_NUL]	= cpu_op_nul,
	[OP_MOV]	= cpu_op_mov,
	[OP_MVI]	= cpu_op_mvi,
	[OP_MVS]	= cpu_op_mvs,
	[OP_PEEK]	= cpu_op_peek,
	[OP_POKE]	= cpu_op_poke,
	[OP_NEG]	= cpu_op_neg,
	[OP_ADD]	= cpu_op_add,
	[OP_SUB]	= cpu_op_sub,
	[OP_MUL]	= cpu_op_mul,
	[OP_IMUL]	= cpu_op_imul,
	[OP_DIV]	= cpu_op_div,
	[OP_IDIV]	= cpu_op_idiv,
	[OP_MOD]	= cpu_op_mod,
	[OP_IMOD]	= cpu_op_imod,
	[OP_NOT]	= cpu_op_not,
	[OP_AND]	= cpu_op_and,
	[OP_OR]		= cpu_op_or,
	[OP_XOR]	= cpu_op_xor,
	[OP_SHL]	= cpu_op_shl,
	[OP_SHR]	= cpu_op_shr,
	[OP_JMP]	= cpu_op_jmp,
	[OP_JE]		= cpu_op_je,
	[OP_JNE]	= cpu_op_jne,
	[OP_JL]		= cpu_op_jl,
	[OP_JLE]	= cpu_op_jle,
	[OP_JG]		= cpu_op_jg,
	[OP_JGE]	= cpu_op_jge,
	[OP_CALL]	= cpu_op_call,
	[OP_RET]	= cpu_op_ret,
	[OP_SYS]	= cpu_op_sys,
	[OP_OFF]	= cpu_op_off,
};

void cpu_op_nul(struct cpu *cpu, struct exe *exe)
{ 
	dbg("nul\n");
}

void cpu_op_mov(struct cpu *cpu, struct exe *exe)
{
	u8 dst = exe->code[cpu->ip++] + cpu->bp;
	u8 src = exe->code[cpu->ip++] + cpu->bp;
	cpu->mem[dst] = cpu->mem[src];

	dbg("mov %%%i, %%%i\n", dst, src);
	if (dst > cpu->sp || src > cpu->sp) {
		fail("attempting to read from call stack!\n");
	}
}

void cpu_op_mvi(struct cpu *cpu, struct exe *exe)
{
	u8 dst = exe->code[cpu->ip++] + cpu->bp;
	u8 val = exe->code[cpu->ip++];
	cpu->mem[dst] = val;

	dbg("mvi %%%i, $%i\n", dst, val);
	if (dst > cpu->sp) {
		fail("attempting to read from call stack!\n");
	}
}

void cpu_op_mvs(struct cpu *cpu, struct exe *exe)
{
	u8 dst = exe->code[cpu->ip++] + cpu->bp;
	u8 src = exe->code[cpu->ip++];

	dbg("mvs %%%i, $%i\n", dst, src);
	while (exe->data[src]) {
		cpu->mem[dst++] = exe->data[src++];
	}

	if (dst > cpu->sp) {
		fail("attempting to read from call stack!\n");
	}
}

// eq. dst = *src
void cpu_op_peek(struct cpu *cpu, struct exe *exe)
{
	u8 dst = exe->code[cpu->ip++] + cpu->bp;
	u8 src = exe->code[cpu->ip++] + cpu->bp;
	cpu->mem[dst] = cpu->mem[cpu->mem[src]];

	dbg("peek %%%i, %%%i\n", dst, src);
	if (dst > cpu->sp || src > cpu->sp || cpu->mem[src] > cpu->sp) {
		fail("attempting to read from call stack!\n");
	}
}

// eq. *dst = src
void cpu_op_poke(struct cpu *cpu, struct exe *exe)
{
	u8 dst = exe->code[cpu->ip++] + cpu->bp;
	u8 src = exe->code[cpu->ip++] + cpu->bp;
	cpu->mem[cpu->mem[dst]] = cpu->mem[src];

	dbg("poke %%%i, %%%i\n", dst, src);
	if (dst > cpu->sp || src > cpu->sp || cpu->mem[dst] > cpu->sp) {
		fail("attempting to read from call stack!\n");
	}
}

void cpu_op_neg(struct cpu *cpu, struct exe *exe)
{
	u8 dst = exe->code[cpu->ip++] + cpu->bp;
	u8 src = exe->code[cpu->ip++] + cpu->bp;
	cpu->mem[dst] = -cpu->mem[src];

	dbg("neg %%%i, %%%i\n", dst, src);
	if (dst > cpu->sp || src > cpu->sp) {
		fail("attempting to read from call stack!\n");
	}
}

void cpu_op_add(struct cpu *cpu, struct exe *exe)
{
	u8 dst = exe->code[cpu->ip++] + cpu->bp;
	u8 op1 = exe->code[cpu->ip++] + cpu->bp;
	u8 op2 = exe->code[cpu->ip++] + cpu->bp;
	cpu->mem[dst] = cpu->mem[op1]
				  + cpu->mem[op2];

	dbg("add %%%i, %%%i, %%%i\n", dst, op1, op2);
	if (dst > cpu->sp || op1 > cpu->sp || op2 > cpu->sp) {
		fail("attempting to read from call stack!\n");
	}
}

void cpu_op_sub(struct cpu *cpu, struct exe *exe)
{
	u8 dst = exe->code[cpu->ip++] + cpu->bp;
	u8 op1 = exe->code[cpu->ip++] + cpu->bp;
	u8 op2 = exe->code[cpu->ip++] + cpu->bp;
	cpu->mem[dst] = cpu->mem[op1]
				  - cpu->mem[op2];

	dbg("sub %%%i, %%%i, %%%i\n", dst, op1, op2);
	if (dst > cpu->sp || op1 > cpu->sp || op2 > cpu->sp) {
		fail("attempting to read from call stack!\n");
	}
}

void cpu_op_mul(struct cpu *cpu, struct exe *exe)
{
	u8 dst = exe->code[cpu->ip++] + cpu->bp;
	u8 op1 = exe->code[cpu->ip++] + cpu->bp;
	u8 op2 = exe->code[cpu->ip++] + cpu->bp;
	cpu->mem[dst] = cpu->mem[op1]
				  * cpu->mem[op2];

	dbg("mul %%%i, %%%i, %%%i\n", dst, op1, op2);
	if (dst > cpu->sp || op1 > cpu->sp || op2 > cpu->sp) {
		fail("attempting to read from call stack!\n");
	}
}

void cpu_op_imul(struct cpu *cpu, struct exe *exe)
{
	u8 dst = exe->code[cpu->ip++] + cpu->bp;
	u8 op1 = exe->code[cpu->ip++] + cpu->bp;
	u8 op2 = exe->code[cpu->ip++] + cpu->bp;
	cpu->mem[dst] = (i8)cpu->mem[op1]
				  * (i8)cpu->mem[op2];

	dbg("imul %%%i, %%%i, %%%i\n", dst, op1, op2);
	if (dst > cpu->sp || op1 > cpu->sp || op2 > cpu->sp) {
		fail("attempting to read from call stack!\n");
	}
}

void cpu_op_div(struct cpu *cpu, struct exe *exe)
{
	u8 dst = exe->code[cpu->ip++] + cpu->bp;
	u8 op1 = exe->code[cpu->ip++] + cpu->bp;
	u8 op2 = exe->code[cpu->ip++] + cpu->bp;
	cpu->mem[dst] = cpu->mem[op1]
				  / cpu->mem[op2];

	dbg("div %%%i, %%%i, %%%i\n", dst, op1, op2);
	if (dst > cpu->sp || op1 > cpu->sp || op2 > cpu->sp) {
		fail("attempting to read from call stack!\n");
	}
}

void cpu_op_idiv(struct cpu *cpu, struct exe *exe)
{
	u8 dst = exe->code[cpu->ip++] + cpu->bp;
	u8 op1 = exe->code[cpu->ip++] + cpu->bp;
	u8 op2 = exe->code[cpu->ip++] + cpu->bp;
	cpu->mem[dst] = (i8)cpu->mem[op1]
				  / (i8)cpu->mem[op2];

	dbg("idiv %%%i, %%%i, %%%i\n", dst, op1, op2);
	if (dst > cpu->sp || op1 > cpu->sp || op2 > cpu->sp) {
		fail("attempting to read from call stack!\n");
	}
}

void cpu_op_mod(struct cpu *cpu, struct exe *exe)
{
	u8 dst = exe->code[cpu->ip++] + cpu->bp;
	u8 op1 = exe->code[cpu->ip++] + cpu->bp;
	u8 op2 = exe->code[cpu->ip++] + cpu->bp;
	cpu->mem[dst] = cpu->mem[op1]
				  % cpu->mem[op2];

	dbg("mod %%%i, %%%i, %%%i\n", dst, op1, op2);
	if (dst > cpu->sp || op1 > cpu->sp || op2 > cpu->sp) {
		fail("attempting to read from call stack!\n");
	}
}

void cpu_op_imod(struct cpu *cpu, struct exe *exe)
{
	u8 dst = exe->code[cpu->ip++] + cpu->bp;
	u8 op1 = exe->code[cpu->ip++] + cpu->bp;
	u8 op2 = exe->code[cpu->ip++] + cpu->bp;
	cpu->mem[dst] = (i8)cpu->mem[op1]
				  % (i8)cpu->mem[op2];

	dbg("imod %%%i, %%%i, %%%i\n", dst, op1, op2);
	if (dst > cpu->sp || op1 > cpu->sp || op2 > cpu->sp) {
		fail("attempting to read from call stack!\n");
	}
}

void cpu_op_not(struct cpu *cpu, struct exe *exe)
{
	u8 dst = exe->code[cpu->ip++] + cpu->bp;
	u8 src = exe->code[cpu->ip++] + cpu->bp;
	cpu->mem[dst] = ~cpu->mem[src];


	dbg("not %%%i, %%%i\n", dst, src);
	if (dst > cpu->sp || src > cpu->sp) {
		fail("attempting to read from call stack!\n");
	}
}

void cpu_op_and(struct cpu *cpu, struct exe *exe)
{
	u8 dst = exe->code[cpu->ip++] + cpu->bp;
	u8 op1 = exe->code[cpu->ip++] + cpu->bp;
	u8 op2 = exe->code[cpu->ip++] + cpu->bp;
	cpu->mem[dst] = cpu->mem[op1]
				  & cpu->mem[op2];

	dbg("and %%%i, %%%i, %%%i\n", dst, op1, op2);
	if (dst > cpu->sp || op1 > cpu->sp || op2 > cpu->sp) {
		fail("attempting to read from call stack!\n");
	}
}

void cpu_op_or(struct cpu *cpu, struct exe *exe)
{
	u8 dst = exe->code[cpu->ip++] + cpu->bp;
	u8 op1 = exe->code[cpu->ip++] + cpu->bp;
	u8 op2 = exe->code[cpu->ip++] + cpu->bp;
	cpu->mem[dst] = cpu->mem[op1]
				  | cpu->mem[op2];

	dbg("or %%%i, %%%i, %%%i\n", dst, op1, op2);
	if (dst > cpu->sp || op1 > cpu->sp || op2 > cpu->sp) {
		fail("attempting to read from call stack!\n");
	}
}

void cpu_op_xor(struct cpu *cpu, struct exe *exe)
{
	u8 dst = exe->code[cpu->ip++] + cpu->bp;
	u8 op1 = exe->code[cpu->ip++] + cpu->bp;
	u8 op2 = exe->code[cpu->ip++] + cpu->bp;
	cpu->mem[dst] = cpu->mem[op1]
				  ^ cpu->mem[op2];

	dbg("xor %%%i, %%%i, %%%i\n", dst, op1, op2);
	if (dst > cpu->sp || op1 > cpu->sp || op2 > cpu->sp) {
		fail("attempting to read from call stack!\n");
	}
}

void cpu_op_shl(struct cpu *cpu, struct exe *exe)
{
	u8 dst = exe->code[cpu->ip++] + cpu->bp;
	u8 op1 = exe->code[cpu->ip++] + cpu->bp;
	u8 op2 = exe->code[cpu->ip++] + cpu->bp;
	cpu->mem[dst] = cpu->mem[op1]
				 << cpu->mem[op2];

	dbg("shl %%%i, %%%i, %%%i\n", dst, op1, op2);
	if (dst > cpu->sp || op1 > cpu->sp || op2 > cpu->sp) {
		fail("attempting to read from call stack!\n");
	}
}

void cpu_op_shr(struct cpu *cpu, struct exe *exe)
{
	u8 dst = exe->code[cpu->ip++] + cpu->bp;
	u8 op1 = exe->code[cpu->ip++] + cpu->bp;
	u8 op2 = exe->code[cpu->ip++] + cpu->bp;
	cpu->mem[dst] = cpu->mem[op1]
				 >> cpu->mem[op2];

	dbg("shr %%%i, %%%i, %%%i\n", dst, op1, op2);
	if (dst > cpu->sp || op1 > cpu->sp || op2 > cpu->sp) {
		fail("attempting to read from call stack!\n");
	}
}

void cpu_op_jmp(struct cpu *cpu, struct exe *exe)
{
	u8 val = exe->code[cpu->ip++];
	cpu->ip = val;

	dbg("jmp $%i\n", val);
}

void cpu_op_je(struct cpu *cpu, struct exe *exe)
{
	u8 src = exe->code[cpu->ip++] + cpu->bp;
	u8 val = exe->code[cpu->ip++];
	i8 cnd = cpu->mem[src];

	if (cnd == 0) {
		cpu->ip = val;
	}

	dbg("je %%%i, $%i\n", src, val);
	if (src > cpu->sp) {
		fail("attempting to read from call stack!\n");
	}
}

void cpu_op_jne(struct cpu *cpu, struct exe *exe)
{
	u8 src = exe->code[cpu->ip++] + cpu->bp;
	u8 val = exe->code[cpu->ip++];
	i8 cnd = cpu->mem[src];

	if (cnd != 0) {
		cpu->ip = val;
	}

	dbg("jne %%%i, $%i\n", src, val);
	if (src > cpu->sp) {
		fail("attempting to read from call stack!\n");
	}
}

void cpu_op_jl(struct cpu *cpu, struct exe *exe)
{
	u8 src = exe->code[cpu->ip++] + cpu->bp;
	u8 val = exe->code[cpu->ip++];
	i8 cnd = cpu->mem[src];

	if (cnd < 0) {
		cpu->ip = val;
	}

	dbg("jl %%%i, $%i\n", src, val);
	if (src > cpu->sp) {
		fail("attempting to read from call stack!\n");
	}
}

void cpu_op_jle(struct cpu *cpu, struct exe *exe)
{
	u8 src = exe->code[cpu->ip++] + cpu->bp;
	u8 val = exe->code[cpu->ip++];
	i8 cnd = cpu->mem[src];

	if (cnd <= 0) {
		cpu->ip = val;
	}

	dbg("jle %%%i, $%i\n", src, val);
	if (src > cpu->sp) {
		fail("attempting to read from call stack!\n");
	}
}

void cpu_op_jg(struct cpu *cpu, struct exe *exe)
{
	u8 src = exe->code[cpu->ip++] + cpu->bp;
	u8 val = exe->code[cpu->ip++];
	i8 cnd = cpu->mem[src];

	if (cnd > 0) {
		cpu->ip = val;
	}

	dbg("jg %%%i, $%i\n", src, val);
	if (src > cpu->sp) {
		fail("attempting to read from call stack!\n");
	}
}

void cpu_op_jge(struct cpu *cpu, struct exe *exe)
{
	u8 src = exe->code[cpu->ip++] + cpu->bp;
	u8 val = exe->code[cpu->ip++];
	i8 cnd = cpu->mem[src];

	if (cnd >= 0) {
		cpu->ip = val;
	}

	dbg("jge %%%i, $%i\n", src, val);
	if (src > cpu->sp) {
		fail("attempting to read from call stack!\n");
	}
}

void cpu_op_call(struct cpu *cpu, struct exe *exe)
{
	cpu->mem[cpu->sp] = cpu->ip;
	cpu->sp = cpu->sp > 0x00
		? cpu->sp - 1
		: cpu->sp;
	u8 val = exe->code[cpu->ip++];
	cpu->ip = val;

	dbg("call $%i\n", val);
}

void cpu_op_ret(struct cpu *cpu, struct exe *exe)
{
	cpu->sp = cpu->sp < 0xFF
		? cpu->sp + 1
		: cpu->sp; 
	cpu->ip = cpu->mem[cpu->sp];
	cpu->ip++;

	dbg("ret\n");
}

void cpu_op_sys(struct cpu *cpu, struct exe *exe)
{
	u8 val = exe->code[cpu->ip++];
	cpu_sys[val](cpu);
}

void cpu_op_off(struct cpu *cpu, struct exe *exe)
{
	u8 val = exe->code[cpu->ip++];
	cpu->bp += val;

	dbg("off $%i\n", val);
}
