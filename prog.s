	mvi %3, $5

label:
	mvi %16, '!'
	mvi %0, $1
	mvi %1, $16
	mvi %2, $1
	sys $0

	mvi %4, $1
	sub %3, %3, %4
	jp %3, label

	mvi %16, $0x10
	mvi %0, $1
	mvi %1, $16
	mvi %2, $1
	sys $0