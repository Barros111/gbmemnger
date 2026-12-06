#include <stdint.h>
#include  <stdio.h>
#include  <stdlib.h>
#include  <string.h>

struct vec{
  void *vector;
  size_t size;
  size_t elem_size;
  size_t index;
};

int vec_push(struct vec *v, const void *elem){
  if(v->index == v->size){

    if(v->size > SIZE_MAX / 2 / v->elem_size){
      fprintf(stderr, "Vector push failed -> max size reached");
      return -1;
    }

    void *temp_vector = realloc(v->vector, v->elem_size*2*v->size);

    if(temp_vector== NULL){
      fprintf(stderr, "Vector push failed -> realloc");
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
  v->vector = malloc(elem_size);
   
  if(v->vector == NULL || elem_size == 0){
    fprintf(stderr, "Vector init failed -> malloc");
    return -1;
  }

  v->size = 1;
  v->elem_size = elem_size;
  v->index = 0;
  
  return 0;
}

int main(int argc, char *argv[])
{

  return EXIT_SUCCESS;
}
