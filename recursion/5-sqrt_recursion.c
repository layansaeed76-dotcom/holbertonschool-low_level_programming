#include "main.h"

/**
 * sqrt_helper - finds the natural square root of n recursively
 * @n: the number
 * @i: the current candidate root
 *
 * Return: the square root of n, or -1 if n has no natural square root
 */
int sqrt_helper(int n, int i)
{
	if (i * i == n)
		return (i);
	if (i * i > n)
		return (-1);

	return (sqrt_helper(n, i + 1));
}

/**
 * _sqrt_recursion - returns the natural square root of a number
 * @n: the number
 *
 * Return: the natural square root of n, or -1 if it does not have one
 */
int _sqrt_recursion(int n)
{
	if (n < 0)
		return (-1);

	return (sqrt_helper(n, 0));
}
