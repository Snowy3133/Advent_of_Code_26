

#include "base.h"
#include "arena.h"
#include "arena.c"
#include <string.h>

#define MAX_SEED_LENGTH 4000

typedef struct {
    u32 length;
    char* data;
} string;


typedef struct {
    u32 start;
    u32 length;
    string* seed;
} password;


static void append_sub_string(string* str, u32 sub_start, u32 sub_end) {
    u32 sub_length = sub_end - sub_start;
    for (u32 i = 0; i < sub_length; i++) {
        str->data[str->length + i] = str->data[sub_end - 1 - i];
    }
    str->length += sub_length;
}

static void copy_string(string* copy_into, char* to_be_copied) {
    u32 index = 0;
    while (to_be_copied[index] != '\0') {
        copy_into->data[index] = to_be_copied[index];
        index++;
    }
    copy_into->length = index;
}

static void read_input(password* pass, const char* path) {
    FILE* fp = fopen(path, "r");

    char line[256];
    u32 line_no = 0;

    while (fgets(line, sizeof(line), fp)) {

        line_no++;
        char seed[MAX_SEED_LENGTH];
        u32 start, length;

        if (sscanf(line, "Seed: %31s", seed) == 1) {
            copy_string(pass->seed, seed);

        } else if (sscanf(line, "Password start: %31" PRIu32, &start) == 1) {
            pass->start = start;

        } else if (sscanf(line, "Password length: %31" PRIu32, &length) == 1) {
            pass->length = length;

        } else {
            printf("Input doesn't match");

        }
    }
    fclose(fp);
}

static void print_sub_string(string* str, u32 start, u32 end) {
    for (u32 i = start; i < end; i++) {
        putchar(str->data[i]);
    }
    putchar('\n');
}

static void part1(password* pass) {
    u32 start = pass->start - 1;
    u32 end = start + pass->length;

    for (u32 u = 1; pass->seed->length < end; u++) {
        u32 sub_start = u - 1;
        append_sub_string(pass->seed, sub_start, sub_start + u);
    }
    print_sub_string(pass->seed, start, end);
}

i32 main(void) {
    
    memory_arena* arena = arena_create(MiB(10));

    password* pass = PUSH_STRUCT(arena, password);
    pass->seed = PUSH_STRUCT(arena, string);
    pass->seed->data = PUSH_ARRAY(arena, char, MAX_SEED_LENGTH);

    read_input(pass, "input.txt");

    part1(pass);

    return 0;
}

