factorial-end:
	mvi %0, $1
	ret

factorial:
	jz %0, factorial-end

	mvi %1, $1
	sub %1, %0, %1

	off $2
	mov %0, %-1
	call factorial
	mov %-1, %0
	off $-2

	mul %0, %0, %1
	ret

main:
	mvi %0, $1

	off $1
	mov %0, %-1
	call factorial
	mov %-1, %0
	off $-1

	mvi %1, '0'
	add %0, %0, %1

	off $1
	mvi %0, $1
	mvi %1, $-1
	mvi %2, $1
	sys $0
	off $-1