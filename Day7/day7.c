
#include "base.h"
#include "arena.h"
#include "arena.c"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_NAME   32
#define TABLE_SIZE (1u << 18)   // power of two; must stay well above the number of names

typedef struct var var;
struct var {
    char name[MAX_NAME];
    char op;          // 'a' = at x,y   'b' = between two vars   't' = offset from a var   0 = never defined
    u8   resolved;
    i64  x, y;        // final position, valid once resolved (signed, so negatives are fine)
    i64  dx, dy;      // offset, for 't'
    var* needed[2];   // direct pointers, so no second lookup is needed later
};

typedef struct {
    var** slots;
    u32   count;
} var_table;

static u32 hash_name(const char* s) {
    u32 h = 2166136261u;    
    while (*s) { h ^= (u8)*s++; h *= 16777619u; }
    return h;
}

static var* get_var(memory_arena* arena, var_table* t, const char* name) {
    u32 i = hash_name(name) & (TABLE_SIZE - 1);
    while (t->slots[i]) {
        if (strcmp(t->slots[i]->name, name) == 0) return t->slots[i];
        i = (i + 1) & (TABLE_SIZE - 1);
    }
    if (++t->count > TABLE_SIZE / 2) { fprintf(stderr, "too many names; raise TABLE_SIZE\n"); exit(1); }

    var* v = PUSH_STRUCT(arena, var);
    if (!v) { fprintf(stderr, "arena out of memory\n"); exit(1); }
    memset(v, 0, sizeof *v);
    memcpy(v->name, name, strlen(name) + 1);   // %31s below guarantees it fits
    t->slots[i] = v;
    return v;
}

static void read_input(memory_arena* arena, var_table* t, const char* path) {
    FILE* fp = fopen(path, "r");
    if (!fp) { perror(path); exit(1); }

    char line[256];
    u32 line_no = 0;
    while (fgets(line, sizeof line, fp)) {
        line_no++;
        char name[MAX_NAME], a[MAX_NAME], b[MAX_NAME];
        long long x, y;

        if (sscanf(line, "%31s is at %lld,%lld", name, &x, &y) == 3) {
            var* v = get_var(arena, t, name);
            v->op = 'a';
            v->x = x;
            v->y = y;
            v->resolved = 1;
        } else if (sscanf(line, "%31s is between %31s and %31s", name, a, b) == 3) {
            var* v = get_var(arena, t, name);
            v->op = 'b';
            v->needed[0] = get_var(arena, t, a);
            v->needed[1] = get_var(arena, t, b);
        } else if (sscanf(line, "%31s is %lld, %lld from %31s", name, &x, &y, a) == 4) {
            var* v = get_var(arena, t, name);
            v->op = 't';
            v->dx = x;
            v->dy = y;
            v->needed[0] = get_var(arena, t, a);
        } else if (strspn(line, " \t\r\n") != strlen(line)) {
            fprintf(stderr, "line %u: couldn't parse: %s", line_no, line);
        }
    }
    fclose(fp);
}

static void resolve(var* v) {
    if (v->resolved) return;

    switch (v->op) {
        case 't':
            resolve(v->needed[0]);
            v->x = v->needed[0]->x + v->dx;
            v->y = v->needed[0]->y + v->dy;
            break;
        case 'b':
            resolve(v->needed[0]);
            resolve(v->needed[1]);
            
            v->x = (v->needed[0]->x + v->needed[1]->x) / 2;
            v->y = (v->needed[0]->y + v->needed[1]->y) / 2;
            break;
        default:
            fprintf(stderr, "'%s' is used but never defined\n", v->name);
            exit(1);
    }
    v->resolved = 1;
}

static void part1(memory_arena* arena, var_table* t) {
    var* shovel = get_var(arena, t, "SHOVEL");
    resolve(shovel);
    printf("%lld,%lld\n", (long long)shovel->x, (long long)shovel->y);
}

i32 main(void) {
    memory_arena* arena = arena_create(MiB(16));

    var_table table = {0};
    table.slots = PUSH_ARRAY_NOT_ZEROED(arena, var*, TABLE_SIZE);   // 2 MiB
    if (!table.slots) { fprintf(stderr, "arena out of memory\n"); return 1; }
    memset(table.slots, 0, TABLE_SIZE * sizeof(var*));

    read_input(arena, &table, "input.txt");
    part1(arena, &table);

    arena_destroy(arena);
    return 0;
}
