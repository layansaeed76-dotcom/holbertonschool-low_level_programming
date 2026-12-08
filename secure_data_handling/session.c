#include <stdlib.h>
#include <string.h>
#include "session.h"

static void secure_clear(unsigned char *buffer, size_t length)
{
	volatile unsigned char *p;

	if (buffer == NULL)
		return;

	p = (volatile unsigned char *)buffer;
	while (length > 0) {
		*p = 0;
		++p;
		--length;
	}
}

session_t *session_create(const char *id, unsigned int uid,
			  const unsigned char *data, size_t data_len)
{
	session_t *s;
	size_t id_len;

	if (id == NULL || (data_len > 0 && data == NULL))
		return NULL;

	id_len = strlen(id);
	if (id_len == (size_t)-1)
		return NULL;

	s = (session_t *)malloc(sizeof(*s));
	if (s == NULL)
		return NULL;

	s->id = NULL;
	s->uid = uid;
	s->data = NULL;
	s->data_len = 0;

	s->id = (char *)malloc(id_len + 1);
	if (s->id == NULL) {
		free(s);
		return NULL;
	}
	memcpy(s->id, id, id_len + 1);

	if (data_len > 0) {
		s->data = (unsigned char *)malloc(data_len);
		if (s->data == NULL) {
			session_destroy(s);
			return NULL;
		}
		memcpy(s->data, data, data_len);
		s->data_len = data_len;
	}

	return s;
}

int session_set_data(session_t *s, const unsigned char *data,
		     size_t data_len)
{
	unsigned char *new_data;

	if (s == NULL)
		return 0;

	if (data_len == 0) {
		if (s->data != NULL) {
			secure_clear(s->data, s->data_len);
			free(s->data);
		}
		s->data = NULL;
		s->data_len = 0;
		return 1;
	}

	if (data == NULL)
		return 0;

	new_data = (unsigned char *)malloc(data_len);
	if (new_data == NULL)
		return 0;

	memcpy(new_data, data, data_len);

	if (s->data != NULL) {
		secure_clear(s->data, s->data_len);
		free(s->data);
	}

	s->data = new_data;
	s->data_len = data_len;
	return 1;
}

void session_destroy(session_t *s)
{
	if (s == NULL)
		return;

	if (s->data != NULL) {
		secure_clear(s->data, s->data_len);
		free(s->data);
	}

	free(s->id);
	free(s);
}
