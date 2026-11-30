#include <stdio.h>

/**
 * factorial - computes n! recursively
 * @n: input number
 *
 * Return: n!
 */
int factorial(int n)
{
	int result;

	if (n <= 1)
		return (1);
	result = n * factorial(n - 1);
	return (result);
}

/**
 * main - entry point
 *
 * Return: 0
 */
int main(void)
{
	int x;

	x = factorial(3);
	printf("%d\n", x);
	return (0);
}
