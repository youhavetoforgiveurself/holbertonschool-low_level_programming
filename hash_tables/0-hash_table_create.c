
#include "hash_tables.h"
#include <stdlib.h>

/**
 * hash_table_create - creates a hash table with empty slots
 * @size: number of slots in the hash table array
 *
 * Return: pointer to the new hash table, or NULL on failure
 */
hash_table_t *hash_table_create(unsigned long int size)
{
	hash_table_t *ht;

	if (size == 0 || size > ((size_t)-1) / sizeof(hash_node_t *))
		return (NULL);

	ht = malloc(sizeof(hash_table_t));
	if (ht == NULL)
		return (NULL);

	ht->array = calloc(size, sizeof(hash_node_t *));
	if (ht->array == NULL)
	{
		free(ht);
		return (NULL);
	}

	ht->size = size;
	return (ht);
}
