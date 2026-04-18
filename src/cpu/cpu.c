#include "cpu.h"

#include <string.h>
#include <stdio.h>

#ifdef VISUAL
#	include <stdlib.h>
#	include <ncurses.h>
#	define HL_BASIC 1
#	define HL_ADDR	2
#	define HL_VALUE	3
#	define HL_CALL	4

static void visualize(struct cpu *cpu)
{
	erase();

	attron(COLOR_PAIR(HL_BASIC));
	printw("============================================================="
		   "==========================================================\n");
	printw("[----] ");
	for (int i = 0; i < 0x10; i++) {
		attron(COLOR_PAIR(HL_BASIC));
		mvprintw(1, 7 + i * 7, "[----] ");
		mvprintw(2 + i, 0, "[----] ");
		attron(COLOR_PAIR(HL_ADDR));
		mvprintw(1, 8 + i * 7, "0x%02X", i);
		mvprintw(2 + i, 1, "0x%02X ", i << 4);
	}

	for (int i = 0; i < 0x100; i++) {
		int x = i % 0x10;
		int y = i / 0x10;

		attron(i < cpu->sp ? COLOR_PAIR(HL_VALUE) : COLOR_PAIR(HL_CALL));
		mvprintw(2 + y, 7 + x * 7, " $%-5i ", cpu->mem[i]);
	}

	refresh();

	if (getch() == 0x1B) {
		endwin();
		exit(EXIT_FAILURE);
	}
}
#endif

void cpu_run(struct cpu *cpu, struct exe *exe)
{
#ifdef VISUAL
	initscr();
	noecho();
	curs_set(0);

	start_color();
	init_pair(HL_BASIC, COLOR_WHITE,	COLOR_BLACK);
	init_pair(HL_ADDR,  COLOR_WHITE,	COLOR_BLACK);
	init_pair(HL_VALUE, COLOR_WHITE,	COLOR_BLACK);
	init_pair(HL_CALL,  COLOR_BLACK,	COLOR_WHITE);
#endif

	cpu->ip = exe->entry;
	cpu->bp = 0x00;
	cpu->sp = 0xFF;
	while (&exe->code[cpu->ip] != exe->data) {
		u8 code = exe->code[cpu->ip++];
		cpu_ops[code](cpu, exe);
#ifdef STEP
		fgetc(stdin);
#endif

#ifdef VISUAL
		visualize(cpu);
#endif
	}

#ifdef VISUAL
	endwin();
#endif
}

void cpu_dump_mem(struct cpu *cpu)
{
	printf("============================================================="
		   "==========================================================\n");
	printf("[----]");
	for (int i = 0; i < 0x10; i++) {
		printf(" [0x%02X]", i);
	}

	for (int i = 0; i < 0x100; i++) {
		if (i % 0x10 == 0) {
			printf("\n[0x%02X] ", i);
		}

		printf(" $%-5i", cpu->mem[i]);
	}
}