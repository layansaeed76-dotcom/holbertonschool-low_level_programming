#include "main.h"

/**
 * check_divisor - checks recursively for a divisor of n
 * @n: the number to check
 * @d: the current divisor to test
 *
 * Return: 1 if n is prime (no divisor found), 0 otherwise
 */
static int check_divisor(int n, int d)
{
	if (d * d > n)
		return (1);
	if (n % d == 0)
		return (0);

	return (check_divisor(n, d + 1));
}

/**
 * is_prime_number - returns 1 if the input integer is a prime number
 * @n: the number to check
 *
 * Return: 1 if n is prime, otherwise 0
 */
int is_prime_number(int n)
{
	if (n < 2)
		return (0);

	return (check_divisor(n, 2));
}
