strlen.exit:
	mov %0, %1
	ret

strlen:
	mvi %1, $0
strlen.L0:
	peek %2, %0
	je %2, strlen.exit
	mvi %2, $1
	add %0, %0, %2
	add %1, %1, %2
	jmp strlen.L0

puts:
	off $1
	mov %0, %-1
	call strlen
	off $-1

	off $2
	mvi %0, $1
	mov %1, %-2
	mov %2, %-1
	sys $0
	off $-2
	ret
	
main:
	mvs %0, "Hello, world!"
	mvi %13, $10
	mvi %14, $0

	off $15
	mvi %0, $0
	call puts
	off $-15