#undef NDEBUG
#include <assert.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "../includes/gbvector.h"

static void liberta(struct vec *v) { free(v->vector); }

static void test_init(void) {
    struct vec v;
    assert(vec_init(&v, sizeof(int)) == 0);
    assert(v.vector != NULL);
    assert(v.elem_size == sizeof(int));
    assert(v.size == 1);
    assert(v.index == 0);
    liberta(&v);
    puts("ok  init");
}

static void test_get_fora_dos_limites(void) {
    struct vec v;
    assert(vec_init(&v, sizeof(int)) == 0);

    assert(vec_get(&v, 0) == NULL);

    int x = 42;
    assert(vec_push(&v, &x) == 0);
    int *p = vec_get(&v, 0);
    assert(p != NULL && *p == 42);
    free(p);

    assert(vec_get(&v, 1) == NULL);
    assert(vec_get(&v, SIZE_MAX) == NULL);

    liberta(&v);
    puts("ok  get fora dos limites");
}

static void test_push_guarda_copia(void) {
    struct vec v;
    assert(vec_init(&v, sizeof(int)) == 0);

    int x = 1;
    assert(vec_push(&v, &x) == 0);
    x = 2;

    int *p = vec_get(&v, 0);
    assert(p != NULL && *p == 1);
    free(p);

    liberta(&v);
    puts("ok  push guarda uma cópia");
}

struct ponto {
    double x, y;
    char nome[13];
};

static void test_structs(void) {
    struct vec v;
    assert(vec_init(&v, sizeof(struct ponto)) == 0);

    for (int i = 0; i < 100; i++) {
        struct ponto pt = {.x = i, .y = -i};
        snprintf(pt.nome, sizeof pt.nome, "p%d", i);
        assert(vec_push(&v, &pt) == 0);
    }
    assert(v.index == 100);

    for (int i = 0; i < 100; i++) {
        struct ponto *pt = vec_get(&v, (size_t)i);
        assert(pt != NULL);
        assert(pt->x == i && pt->y == -i);
        char esperado[13];
        snprintf(esperado, sizeof esperado, "p%d", i);
        assert(strcmp(pt->nome, esperado) == 0);
        free(pt);
    }

    vec_free(&v);
    puts("ok  structs");
}

static void test_muitos_pushes(void) {
    const size_t N = 1000000;
    struct vec v;
    assert(vec_init(&v, sizeof(int)) == 0);

    size_t crescimentos = 0;
    size_t cap_anterior = v.size;

    for (size_t i = 0; i < N; i++) {
        int x = (int)(i * 7 + 3);
        assert(vec_push(&v, &x) == 0);
        assert(v.index == i + 1);
        assert(v.index <= v.size);
        if (v.size != cap_anterior) {
            crescimentos++;
            cap_anterior = v.size;
        }
    }

    printf("    %zu crescimentos para %zu pushes (capacidade final %zu)\n",
           crescimentos, N, v.size);
    assert(crescimentos <= 21);

    for (size_t i = 0; i < N; i++) {
        int *p = vec_get(&v, i);
        assert(p != NULL);
        assert(*p == (int)(i * 7 + 3));
        free(p);
    }

    liberta(&v);
    puts("ok  1 000 000 de pushes e gets");
}

static void test_init_elem_size_zero(void) {
    struct vec v;
    assert(vec_init(&v, 0) == -1);
    puts("ok  init recusa elem_size 0");
}

int main(void) {
    test_init();
    test_get_fora_dos_limites();
    test_push_guarda_copia();
    test_structs();
    test_muitos_pushes();
    test_init_elem_size_zero();
    puts("\ntodos os testes passaram");
    return 0;
}
