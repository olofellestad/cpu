#include "cpu.h"

#include <stdlib.h>
#include <unistd.h>
#include <fcntl.h>

bool exe_open(struct exe *exe, char *filename)
{
	int fd = open(filename, O_RDONLY);
	if (fd == -1) {
		return false;
	}

	u32 magic = 0;
	read(fd, &magic, 4);
	if (magic != 0xAAAAAAAA) {
		goto err;
	}

	u8 size = 0;
	read(fd, &size, 1);

	u8 code = 0;
	read(fd, &code, 1);

	u8 data = 0;
	read(fd, &data, 1);

	read(fd, &exe->entry, 1);

	exe->source = malloc(size);
	read(fd, exe->source, size);

	exe->code = exe->source + code;
	exe->data = exe->source + data;

	close(fd);
	return true;

err:
	close(fd);
	return false;
}

void exe_close(struct exe *exe)
{
	free(exe->source);
}
