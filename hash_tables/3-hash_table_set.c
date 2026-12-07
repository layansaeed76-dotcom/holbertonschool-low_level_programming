#include "hash_tables.h"

/**
 * create_node - creates a new hash node
 * @key: the key
 * @value: the value, will be duplicated
 * @next: pointer to the next node
 *
 * Return: pointer to the new node, or NULL if it failed
 */
static hash_node_t *create_node(const char *key, const char *value,
				hash_node_t *next)
{
	hash_node_t *new;

	new = malloc(sizeof(hash_node_t));
	if (new == NULL)
		return (NULL);

	new->key = strdup(key);
	new->value = strdup(value);
	if (new->key == NULL || new->value == NULL)
	{
		free(new->key);
		free(new->value);
		free(new);
		return (NULL);
	}
	new->next = next;

	return (new);
}

/**
 * hash_table_set - adds or updates an element in a hash table
 * @ht: the hash table
 * @key: the key, cannot be an empty string
 * @value: the value associated with the key, will be duplicated
 *
 * Return: 1 if it succeeded, 0 otherwise
 */
int hash_table_set(hash_table_t *ht, const char *key, const char *value)
{
	unsigned long int idx;
	hash_node_t *node, *new;
	char *val_copy;

	if (ht == NULL || ht->array == NULL || key == NULL ||
	    key[0] == '\0' || value == NULL)
		return (0);

	idx = key_index((const unsigned char *)key, ht->size);

	for (node = ht->array[idx]; node != NULL; node = node->next)
	{
		if (strcmp(node->key, key) == 0)
		{
			val_copy = strdup(value);
			if (val_copy == NULL)
				return (0);
			free(node->value);
			node->value = val_copy;
			return (1);
		}
	}

	new = create_node(key, value, ht->array[idx]);
	if (new == NULL)
		return (0);

	ht->array[idx] = new;

	return (1);
}
