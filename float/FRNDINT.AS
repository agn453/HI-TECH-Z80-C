	psect	text

;	double	frndint(val)
;	double	val;

;	Convert the argument to an integral value with ftol (it drops the
;	fraction unless ROUND is set there), return as a double. floor() and ceil() adjust the result.

	global	__frndint, altof, ftol

__frndint:
	pop	bc	;return addr
	pop	de
	pop	hl	;float val
	push	hl
	push	de
	push	bc
	call	ftol
	jp	altof
