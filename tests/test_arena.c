/* Phase 2 tests: arena_init, arena_alloc, arena_reset.
 *
 * Expects a header with struct arena and:
 *   void  arena_init(struct arena *a, void *buf, size_t size);
 *   void *arena_alloc(struct arena *a, size_t size, size_t align);
 *   void  arena_reset(struct arena *a);
 *
 * Build from the project root (adjust file names):
 *   gcc -std=c11 -Wall -Wextra -Wpointer-arith -g -fsanitize=address,undefined \
 *       -Iincludes tests/test_arena.c src/gbarena.c -o test_arena && ./test_arena
 */
#undef NDEBUG /* asserts run whatever the build type */
#include <assert.h>
#include <stdalign.h>
#include <stdint.h>
#include <stdio.h>
#include <string.h>
#include <stddef.h>

#include "../includes/gbarena.h"

#define BUF_SIZE   4096
#define GUARD      64
#define GUARD_BYTE 0xAB

/* Backing memory aligned to 64, so backing + 1 is guaranteed misaligned. */
static alignas(64) unsigned char backing[GUARD + BUF_SIZE + 1 + GUARD];

static int is_aligned(const void *p, size_t align) {
    return ((uintptr_t)p % align) == 0;
}

/* Is the block [p, p + n) fully inside [buf, buf + size)? */
static int inside(const void *p, size_t n, const void *buf, size_t size) {
    uintptr_t start = (uintptr_t)buf;
    uintptr_t end = start + size;
    uintptr_t b = (uintptr_t)p;
    return b >= start && b <= end && n <= end - b;
}

static void test_init(void) {
    struct arena a;
    arena_init(&a, backing, BUF_SIZE);
    /* Field names as in your struct: rename here if you rename them. */
    assert((void *)a.base == (void *)backing);
    assert(a.offset == 0);
    assert(a.size == BUF_SIZE);
    puts("ok  init");
}

static void check_alignment(unsigned char *buf) {
    static const size_t aligns[] = {1, 2, 4, 8, 16, 64};
    struct arena a;
    arena_init(&a, buf, BUF_SIZE);

    for (size_t round = 0; round < 5; round++) {
        for (size_t i = 0; i < sizeof aligns / sizeof aligns[0]; i++) {
            size_t n = 1 + round * 3; /* odd sizes push the offset off every boundary */
            void *p = arena_alloc(&a, n, aligns[i]);
            assert(p != NULL);
            assert(is_aligned(p, aligns[i]));
            assert(inside(p, n, buf, BUF_SIZE));
            memset(p, 0xCD, n);
        }
    }
}

static void test_alignment(void) {
    check_alignment(backing);     /* base aligned to 64 */
    check_alignment(backing + 1); /* base deliberately misaligned */
    puts("ok  alignment (aligned and misaligned base)");
}

static void test_no_overlap(void) {
    struct arena a;
    arena_init(&a, backing, BUF_SIZE);

    unsigned char *blocks[100];
    size_t sizes[100];
    for (int i = 0; i < 100; i++) {
        sizes[i] = (size_t)(i % 7) + 1;
        blocks[i] = arena_alloc(&a, sizes[i], (size_t)1 << (i % 4)); /* 1, 2, 4, 8 */
        assert(blocks[i] != NULL);
        memset(blocks[i], i, sizes[i]); /* each block gets its own pattern */
    }
    for (int i = 0; i < 100; i++)
        for (size_t j = 0; j < sizes[i]; j++)
            assert(blocks[i][j] == (unsigned char)i);

    puts("ok  blocks do not overlap");
}

static void fill_guards(unsigned char *buf, size_t size) {
    memset(buf - GUARD, GUARD_BYTE, GUARD);
    memset(buf + size, GUARD_BYTE, GUARD);
}

static void check_guards(const unsigned char *buf, size_t size) {
    for (size_t i = 1; i <= GUARD; i++)
        assert(buf[-(ptrdiff_t)i] == GUARD_BYTE); /* before the buffer */
    for (size_t i = 0; i < GUARD; i++)
        assert(buf[size + i] == GUARD_BYTE);      /* after the buffer */
}

static void test_full(void) {
    unsigned char *buf = backing + GUARD; /* 64-aligned, with guard bytes around it */
    const size_t size = 100;
    fill_guards(buf, size);

    struct arena a;
    arena_init(&a, buf, size);

    /* Exact fit, then nothing left. */
    void *p = arena_alloc(&a, size, 1);
    assert(p != NULL);
    memset(p, 0xEE, size);
    assert(arena_alloc(&a, 1, 1) == NULL);

    /* Bigger than the whole buffer. */
    arena_reset(&a);
    assert(arena_alloc(&a, size + 1, 1) == NULL);

    /* Padding counts: 3 bytes are free, but aligning to 8 needs 7 bytes of padding first. */
    arena_reset(&a);
    assert(arena_alloc(&a, 97, 1) != NULL);
    assert(arena_alloc(&a, 1, 8) == NULL);
    /* A failed alloc must not consume space: the 3 bytes are still there. */
    void *tail = arena_alloc(&a, 3, 1);
    assert(tail != NULL);
    memset(tail, 0xEE, 3);
    assert(arena_alloc(&a, 1, 1) == NULL);

    /* Fill with small blocks until it refuses. */
    arena_reset(&a);
    size_t count = 0;
    void *q;
    while ((q = arena_alloc(&a, 7, 8)) != NULL) {
        assert(inside(q, 7, buf, size));
        memset(q, 0xEE, 7);
        count++;
    }
    assert(count == 12); /* offsets 0, 8, ..., 88; the next one would end at 103 */

    check_guards(buf, size);
    puts("ok  full arena returns NULL and never writes outside the buffer");
}

static void test_huge_requests(void) {
    struct arena a;
    arena_init(&a, backing, BUF_SIZE);

    assert(arena_alloc(&a, 10, 1) != NULL);
    assert(arena_alloc(&a, SIZE_MAX, 1) == NULL);
    assert(arena_alloc(&a, SIZE_MAX - 5, 1) == NULL);  /* offset + size would wrap around */
    assert(arena_alloc(&a, SIZE_MAX - 5, 64) == NULL); /* same, with padding on top */
    assert(arena_alloc(&a, 10, 1) != NULL);            /* still usable afterwards */

    puts("ok  huge requests are refused without wrapping around");
}

static void test_reset(void) {
    struct arena a;
    arena_init(&a, backing, BUF_SIZE);

    void *first = arena_alloc(&a, 100, 16);
    assert(first != NULL);
    assert(arena_alloc(&a, 200, 8) != NULL);

    arena_reset(&a);
    void *again = arena_alloc(&a, 100, 16);
    assert(again == first); /* the same memory is handed out again */

    arena_reset(&a);
    assert(arena_alloc(&a, BUF_SIZE, 1) != NULL); /* the whole buffer is free again */

    puts("ok  reset reuses the memory");
}

int main(void) {
    test_init();
    test_alignment();
    test_no_overlap();
    test_full();
    test_huge_requests();
    test_reset();
    puts("\nall tests passed");
    return 0;
}
