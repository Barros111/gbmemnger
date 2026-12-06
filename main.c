#include <stddef.h>
#include  <stdio.h>
#include  <stdlib.h>

struct vec{
  void *vector;
  size_t size;
  int index;
};

int vec_init(struct vec *v, size_t elem_size){
  v = malloc(sizeof(struct vec)*elem_size);
  
  if(v == NULL){
    fprintf(stderr, "Vector init failed -> malloc");
    return -1;
  }

  return 0;
}

int main(int argc, char *argv[])
{

  return EXIT_SUCCESS;
}
