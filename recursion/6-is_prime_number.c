#include "main.h"

/**
 * prime_check - Checks whether n has an odd divisor.
 * @n: The number to check.
 * @divisor: The current divisor to test.
 *
 * Return: 1 if n is prime, otherwise 0.
 */
int prime_check(int n, int divisor)
{
	if (divisor > n / divisor)
		return (1);
	if (n % divisor == 0)
		return (0);

	return (prime_check(n, divisor + 2));
}

/**
 * is_prime_number - Checks whether a number is prime.
 * @n: The number to check.
 *
 * Return: 1 if n is prime, otherwise 0.
 */
int is_prime_number(int n)
{
	if (n < 2)
		return (0);
	if (n == 2)
		return (1);
	if (n % 2 == 0)
		return (0);

	return (prime_check(n, 3));
}
