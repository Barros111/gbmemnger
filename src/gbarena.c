#include <stdint.h>
#include <stdio.h>
#include <string.h>
#include "../includes/gbarena.h"

void arena_init(struct arena *a, void *buf, size_t size){
  if(buf == NULL || size == 0 || a == NULL){
    fprintf(stderr, "Arena init failed -> bad parameters\n");
    return;
  }

  a->base = buf;
  a->size = size;
  a->offset = 0;
}

void *arena_alloc(struct arena *a, size_t size, size_t align){
  if(a == NULL || size == 0 || align == 0){
    fprintf(stderr, "Arena alloc failed -> bad parameters\n");
    return NULL;
  }

  char *current_adress = a->base + a->offset;
  char *reference_adress = current_adress;
  size_t remainder;
  
  if((remainder = (uintptr_t)current_adress % align) != 0){
    current_adress += (align-remainder);
  }

  size_t padding = current_adress - reference_adress;

  if(padding > a->size - a->offset){
    fprintf(stderr, "Arena alloc failed -> padding is too big\n");
    return NULL;

  }
  if(size > (a->size - a->offset)-padding){
    fprintf(stderr, "Arena alloc failed -> size is too big\n");
    return NULL;
  }

  a->offset += (current_adress - reference_adress)+size;
  return current_adress;
}

void arena_reset(struct arena *a){
  a->offset = 0;
}
