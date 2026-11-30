#include <stdio.h>
#include <stdlib.h>

/**
 * main - shows pointer aliasing on the heap
 *
 * Return: 0 on success, 1 on failure
 */
int main(void)
{
	int *a;
	int *b;

	a = malloc(sizeof(int));
	if (a == NULL)
		return (1);
	*a = 10;
	b = a;
	*b = 20;
	printf("a=%p b=%p *a=%d\n", (void *)a, (void *)b, *a);
	free(a);
	return (0);
}
