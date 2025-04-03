#include "cpu.h"

int main(int argc, char **argv)
{
	struct exe exe = {};
	if (!exe_open(&exe, argv[1])) {
		return 1;
	}

	struct cpu cpu = {};
	cpu_run(&cpu, &exe);
#ifndef VISUAL
	cpu_dump_mem(&cpu);
#endif
	exe_close(&exe);
	return 0;
}