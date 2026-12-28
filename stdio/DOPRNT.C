#include	<stdio.h>
#include	<stdlib.h>
#include	<ctype.h>
#include	<string.h>


/*
 *	doprnt for Z80
 */

extern int	_pnum();

static int	ival;
static char *	x;
static FILE *	ffile;
static int	nout;
static char	perr;

static
pputc(c)
char	c;
{
	if(putc(c, ffile) == EOF)
		perr = 1;
	else
		nout++;
}

/* _pnum() gives hex digits as A-F; %x wants a-f */
static
lputc(c)
int	c;
{
	pputc(c >= 'A' ? c + ('a' - 'A') : c);
}

static char *
icvt(cp)
register char *	cp;
{
	ival = atoi(cp);
	while(isdigit((unsigned)*cp))
		cp++;
	return cp;
}

_doprnt(file, f, a)
FILE *	file;
register char *		f;
int *		a;
{
	char	c;
	uchar	fill;
	int	left, width, prec;
	unsigned int	i;
	uchar	base, sign;
	unsigned int	len;

	nout = 0;
	perr = 0;
	ffile = file;
	while(c = *f++)
		if(c != '%')
			pputc(c);
		else {
			base = 10;
			width = 0;
			sign = 0;
			left = 0;
			len = sizeof(int)/sizeof *a;
			if(*f == '-') {
				f++;
				left++;
			}
			fill = *f == '0';
			if(isdigit((unsigned)*f)) {
				f = icvt(f);
				width = ival;
			} else if(*f == '*') {
				width = *a++;
				f++;
				if(width < 0) {
					left = 1;
					width = -width;
				}
			}
			if(*f == '.')
				if(*++f == '*') {
					prec = *a++;
					f++;
				} else {
					f = icvt(f);
					prec = ival;
				}
			else
				prec = fill ? width : 0;
			if(*f == 'l') {
				f++;
				len = sizeof(long)/sizeof *a;
			}
			switch(c = *f++) {

			case 0:
				return perr ? EOF : nout;
			case 'o':
			case 'O':
				base = 8;
				break;
			case 'd':
			case 'D':
			case 'i':
				sign = 1;
				break;

			case 'x':
			case 'X':
				base = 16;
				break;

			case 's':
				x = *(char **)a;
				a += sizeof(char *)/sizeof *a;
				if(!x)
					x = "(null)";
				i = strlen(x);
dostring:
				if(prec && prec < i)
					i = prec;
				if(width > i)
					width -= i;
				else
					width = 0;
				if(!left)
					while(width--)
						pputc(' ');
				while(i--)
					pputc(*x++);
				if(left)
					while(width--)
						pputc(' ');
				continue;
			case 'c':
				c = *a++;
			default:
				x = &c;
				i = 1;
				goto dostring;

			case 'u':
				break;
			}
			if(left) {
				left = width;
				width = 0;
			}
			if(isupper(c) && c != 'X')	/* %D %O %U are long */
				len = sizeof(long)/sizeof *a;
			width = _pnum((len == sizeof(int)/sizeof *a ? (sign ? (long)*a : (unsigned long)*a) : *(long *)a), prec, width, sign, base, c == 'x' ? lputc : pputc);
			a += len;
			while(left-- > width)
				pputc(' ');
		}
	return perr ? EOF : nout;
}
