#ifndef GBMEMNGER_GBVECTOR_H
#define  GBMEMNGER_GBVECTOR_H

#include <stdio.h>

struct vec{
  void *vector;
  size_t size;
  size_t elem_size;
  size_t index;
};

int   vec_init(struct vec *v, size_t elem_size);
int   vec_push(struct vec *v, const void *elem);
void *vec_get(struct vec *v, size_t index);
/* this func frees the vector not the struct.
 * struct will have a NULL vector and the rest is 0
 * to use the same struct again vec_init has to be called*/
void  vec_free(struct vec *v);

#endif /*GBMEMNGER_GBVECTOR_H*/
