#include <stdio.h>
#include <string.h>

static char *names[] = {"alice", "bob", "carol"};

/**
 * find_name - looks for a name in the table
 * @key: name to look for
 *
 * Return: pointer to the name, or NULL if not found
 */
char *find_name(const char *key)
{
	int i;

	for (i = 0; i < 3; i++)
	{
		if (strcmp(names[i], key) == 0)
			return (names[i]);
	}
	return (NULL);
}

/**
 * main - entry point
 *
 * Return: 0
 */
int main(void)
{
	char *p;

	p = find_name("dave");
	printf("len=%lu\n", (unsigned long)strlen(p));
	return (0);
}
