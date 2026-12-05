#include "main.h"

/**
 * sqrt_search - Searches for the natural square root of a number.
 * @n: The number to find the square root of.
 * @low: The lower search boundary.
 * @high: The upper search boundary.
 *
 * Return: The natural square root of n, or -1 if none exists.
 */
int sqrt_search(int n, int low, int high)
{
	int mid;

	if (low > high)
		return (-1);

	mid = low + (high - low) / 2;
	if (mid == n / mid && n % mid == 0)
		return (mid);
	if (mid > n / mid)
		return (sqrt_search(n, low, mid - 1));

	return (sqrt_search(n, mid + 1, high));
}

/**
 * _sqrt_recursion - Returns the natural square root of a number.
 * @n: The number to find the square root of.
 *
 * Return: The natural square root of n, or -1 if none exists.
 */
int _sqrt_recursion(int n)
{
	if (n < 0)
		return (-1);
	if (n == 0 || n == 1)
		return (n);

	return (sqrt_search(n, 1, n / 2));
}
