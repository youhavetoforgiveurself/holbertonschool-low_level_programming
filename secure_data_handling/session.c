session_t *session_create(const char *id, unsigned int uid,
                          const unsigned char *data, size_t data_len)
{
	session_t *s;

	if (id == NULL || (data_len > 0 && data == NULL))
		return (NULL);

	s = malloc(sizeof(*s));
	if (s == NULL)
		return (NULL);

	s->id = malloc(strlen(id) + 1);
	if (s->id == NULL)
	{
		free(s);
		return (NULL);
	}
	strcpy(s->id, id);

	s->uid = uid;
	s->data = NULL;
	s->data_len = data_len;

	if (data_len > 0)
	{
		s->data = malloc(data_len);
		if (s->data == NULL)
		{
			free(s->id);
			free(s);
			return (NULL);
		}
		memcpy(s->data, data, data_len);
	}
	return (s);
}
