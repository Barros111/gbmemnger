#include  <stdio.h>
#include  <stdlib.h>

struct vec{
  void *vector;
  size_t size;
  size_t elem_size;
  size_t index;
};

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
