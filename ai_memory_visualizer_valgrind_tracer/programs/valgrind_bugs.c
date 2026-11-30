#include <stdio.h>
#include <stdlib.h>

/**
 * main - triggers four different memory errors on purpose
 *
 * Return: 0
 */
int main(void)
{
	int *leak;
	int *arr;
	int *uninit;
	int *freed;

	leak = malloc(10 * sizeof(int));
	if (leak == NULL)
		return (1);
	leak[0] = 1;
	leak = NULL;

	arr = malloc(3 * sizeof(int));
	if (arr == NULL)
		return (1);
	arr[3] = 99;

	uninit = malloc(sizeof(int));
	if (uninit == NULL)
		return (1);
	if (*uninit > 0)
		printf("positive\n");

	freed = malloc(sizeof(int));
	if (freed == NULL)
		return (1);
	*freed = 5;
	free(freed);
	printf("%d\n", *freed);

	free(arr);
	free(uninit);
	return (0);
}
