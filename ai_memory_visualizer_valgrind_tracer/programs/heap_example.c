#include <stdio.h>
#include <stdlib.h>

/**
 * main - allocates, fills, prints and frees a heap array
 *
 * Return: 0 on success, 1 on failure
 */
int main(void)
{
	int *arr;
	int i;

	arr = malloc(3 * sizeof(int));
	if (arr == NULL)
		return (1);
	for (i = 0; i < 3; i++)
		arr[i] = i * 10;
	for (i = 0; i < 3; i++)
		printf("arr[%d]=%d\n", i, arr[i]);
	free(arr);
	return (0);
}
