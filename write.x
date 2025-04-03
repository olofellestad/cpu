def strlen(let *x)
{
	let n = 0;			// mvi %0, $0
	while (*x) {		// peek %2, %1 : je %2, strlen.exit
		n++;			// mvi %2, $1 : add %0, %0, %2
		x++;			// add %1, %1, %2
	}

	return n;
}

def puts(let *x)
{
	let n = strlen(x);
	__sys_write(1, x, n);
}

def main()
{
	let x = "Hello, world!\n";
	puts(&x);
}