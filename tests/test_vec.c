/* Testes da Fase 1: vec_init, vec_push, vec_get.
 *
 * Precisa de um vec.h com a struct vec e os protótipos.
 *
 * Compilar sem CMake (ajusta os caminhos):
 *   gcc -std=c11 -Wall -Wextra -Wpointer-arith -g -fsanitize=address,undefined \
 *       -Iinclude tests/test_vec.c src/vec.c -o test_vec && ./test_vec
 *
 * As mensagens "index out of bounds" no stderr são esperadas: vêm dos testes
 * que pedem índices inválidos de propósito.
 */
#undef NDEBUG /* os assert correm seja qual for o tipo de build */
#include <assert.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "vec.h"

/* Enquanto não tens o vec_free. Depois troca o corpo por vec_free(v). */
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

    assert(vec_get(&v, 0) == NULL); /* vetor vazio */

    int x = 42;
    assert(vec_push(&v, &x) == 0);
    int *p = vec_get(&v, 0);
    assert(p != NULL && *p == 42);
    free(p); /* o teu get devolve uma cópia alocada */

    assert(vec_get(&v, 1) == NULL);        /* logo a seguir ao último */
    assert(vec_get(&v, SIZE_MAX) == NULL); /* muito longe */

    liberta(&v);
    puts("ok  get fora dos limites");
}

static void test_push_guarda_copia(void) {
    struct vec v;
    assert(vec_init(&v, sizeof(int)) == 0);

    int x = 1;
    assert(vec_push(&v, &x) == 0);
    x = 2; /* mudar a variável original não pode mudar o vetor */

    int *p = vec_get(&v, 0);
    assert(p != NULL && *p == 1);
    free(p);

    liberta(&v);
    puts("ok  push guarda uma cópia");
}

struct ponto {
    double x, y;
    char nome[13]; /* tamanho "estranho" de propósito: a struct leva padding */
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

    liberta(&v);
    puts("ok  structs");
}

static void test_muitos_pushes(void) {
    const size_t N = 1000000;
    struct vec v;
    assert(vec_init(&v, sizeof(int)) == 0);

    /* Cada vez que o size muda, houve um realloc. */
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
    /* A duplicar a partir de 1: 2^20 = 1 048 576 >= 1 000 000, logo 20. */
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
    test_init_elem_size_zero(); /* fica em último: falha até tratares este caso */
    puts("\ntodos os testes passaram");
    return 0;
}
