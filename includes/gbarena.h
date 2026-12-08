#ifndef GBMEMNGER_GBVECTOR_H
#define GBMEMNGER_GBVECTOR_H

#include <stdio.h>

struct arena{
  char *base;
  size_t offset;
  size_t size;
};

void  arena_init(struct arena *a, void *buf, size_t size);
void *arena_alloc(struct arena *a, size_t size, size_t align);
void  arena_reset(struct arena *a);

#endif /*GBMEMNGER_GBVECTOR_H*/
