#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "../includes/gbvector.h"

void vec_free(struct vec *v){
  free(v->vector);
  v->vector = NULL;
  v->size = 0;
  v->elem_size = 0;
  v->index = 0;
}

void *vec_get(struct vec *v, size_t index){
  if(v->index <= index){
    fprintf(stderr, "Vector get failed -> index out of bounds\n");
    return NULL;
  }
  
  void *result = malloc(v->elem_size);
  if(result == NULL){
    fprintf(stderr, "Vector get failed -> malloc\n");
    return NULL;
  }
  
  memcpy(result, (char*) v->vector+(index*v->elem_size),v->elem_size);

  return result;
}

int vec_push(struct vec *v, const void *elem){
  if(v->index == v->size){

    if(v->size > SIZE_MAX / 2 / v->elem_size){
      fprintf(stderr, "Vector push failed -> max size reached\n");
      return -1;
    }

    void *temp_vector = realloc(v->vector, v->elem_size*2*v->size);

    if(temp_vector== NULL){
      fprintf(stderr, "Vector push failed -> realloc\n");
      return -1;
    }
    v->vector = temp_vector;

    v->size = v->size * 2;
  }

  memcpy((char*) v->vector+(v->index*v->elem_size), elem, v->elem_size);
  v->index++;

  return 0;
}

int vec_init(struct vec *v, size_t elem_size){
  if(elem_size == 0){
    fprintf(stderr, "Vector init failed -> element size cant be 0\n");
    return -1;
  }

  v->vector = malloc(elem_size);
  if(v->vector == NULL){
    fprintf(stderr, "Vector init failed -> malloc\n");
    return -1;
  }

  v->size = 1;
  v->elem_size = elem_size;
  v->index = 0;
  
  return 0;
}
