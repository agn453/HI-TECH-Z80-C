;	ftol - convert floating to long, by using lower bits can also
;	be used to convert from float to int or char

;	The value is truncated towards zero, as C requires. To get the
;	original behaviour (round to nearest), set ROUND to true, assemble
;	and replace ftol.obj in LIBF.LIB.

false	equ	0
true	equ	.not. false

ROUND	equ	false		; Original rounding (off)

	psect	text
	global	ftol
	global	alrsh, allsh

	cond	ROUND

	global	negmant

ftol:
	bit	7,h		;test sign
	call	nz,negmant	;negate mantissa if required
	ld	a,h		;get exponent
	res	7,a		;mask sign off
	sub	64+24		;remove offset
	ld	b,a		;save shift count
	ld	a,h		;get exponent, sign
	rla
	sbc	a,a		;sign extend
	ld	h,a		;put back
	bit	7,b		;test sign
	jp	z,allsh		;shift it left
	ld	a,b		;get the count
	neg			;make +ve
	dec	a		;and reduce it one
	ld	b,a		;put back in b
	call	nz,alrsh	;shift right
	ex	de,hl
	ld	bc,1		;add one for rounding
	add	hl,bc
	ld	b,c
	ex	de,hl
	jp	nc,alrsh	;and shift down one more
	inc	hl		;add in carry first
	jp	alrsh

	endc

	cond	.not. ROUND

; Truncate version
ftol:
	ld	a,h		;get exponent
	and	7fh		;mask sign off
	sub	64+24		;remove offset
	ld	b,a		;save shift count
	push	hl		;save sign
	ld	h,0		;HLDE is now the 24 bit mantissa
	bit	7,b		;test sign of count
	jr	nz,1f
	call	allsh		;shift it left
	jr	2f
1:
	xor	a
	sub	b		;make +ve
	ld	b,a		;put back in b
	call	alrsh		;shift right, the fraction is lost
2:
	pop	bc		;get sign
	bit	7,b
	ret	z
	xor	a		;negate the result
	sub	e
	ld	e,a
	ld	a,0
	sbc	a,d
	ld	d,a
	ld	a,0
	sbc	a,l
	ld	l,a
	ld	a,0
	sbc	a,h
	ld	h,a
	ret

	endc
