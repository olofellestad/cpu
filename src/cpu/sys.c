#include "cpu.h"

#include <stdlib.h>
#include <stdio.h>
#include <unistd.h>

static void cpu_sys_write(struct cpu *cpu);

cpu_sys_t cpu_sys[SYS_MAX] = {
	[SYS_WRITE] = cpu_sys_write,
};

void cpu_sys_write(struct cpu *cpu)
{
	u8 arg1 = cpu->mem[0 + cpu->bp];
	u8 arg2 = cpu->mem[1 + cpu->bp];
	u8 arg3 = cpu->mem[2 + cpu->bp];

	if ((u8)(arg2 + arg3) > 0xFF) {
		fail("attempting to write past memory!\n");
	}

	int fd = arg1;
	char *s = (char*)&cpu->mem[arg2];
	size_t n = arg3;
	write(fd, s, n);

	dbg("\e[94mwrite\e[m $%i, $%i, $%i\n", arg1, arg2, arg3);
}
