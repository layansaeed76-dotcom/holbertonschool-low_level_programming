#include <stdarg.h>
#include <unistd.h>
#include "main.h"

static int print_unsigned(unsigned int u)
{
	char buf[10];
	int i = 0, count = 0;

	do {
		buf[i++] = '0' + (u % 10);
		u /= 10;
	} while (u);

	while (i--)
	{
		write(1, &buf[i], 1);
		count++;
	}
	return (count);
}

static int print_int(int n)
{
	unsigned int u;
	int count = 0;

	if (n < 0)
	{
		write(1, "-", 1);
		count++;
		u = -(unsigned int)n;
	}
	else
		u = (unsigned int)n;

	return (count + print_unsigned(u));
}

int _printf(const char *format, ...)
{
	va_list args;
	int count = 0;
	char c;
	const char *s;

	if (format == NULL)
		return (-1);

	va_start(args, format);

	while (*format)
	{
		if (*format == '%')
		{
			format++;
			if (*format == '\0')
				break;

			if (*format == 'c')
			{
				c = (char)va_arg(args, int);
				write(1, &c, 1);
				count++;
			}
			else if (*format == 's')
			{
				s = va_arg(args, const char *);
				if (s == NULL)
					s = "(null)";
				while (*s)
				{
					write(1, s, 1);
					s++;
					count++;
				}
			}
			else if (*format == '%')
			{
				write(1, "%", 1);
				count++;
			}
			else if (*format == 'd' || *format == 'i')
			{
				count += print_int(va_arg(args, int));
			}
			else
			{
				write(1, "%", 1);
				write(1, format, 1);
				count += 2;
			}
		}
		else
		{
			write(1, format, 1);
			count++;
		}
		format++;
	}

	va_end(args);
	return (count);
}
