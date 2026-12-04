
#include <stdio.h>
#include <inttypes.h>
#include "base.h"

void copy_sub_sequence(char* sequence, u32 size, char* sub_sequence) {
    for (u32 i = 0; i < size; i++) {
        sub_sequence[i] = sequence[i];
    }
}

u32 does_sub_match(char* sequence, u32 seq_length, char* sub_sequence, u32 sub_seq_length) {
    for (u32 i = 0; i < seq_length; i++) {
        if (sequence[i] != sub_sequence[i % (sub_seq_length)]) {
            if (sequence[i] != '?') {
                if (sub_sequence[i % (sub_seq_length)] == '?') {
                    sub_sequence[i % (sub_seq_length)] = sequence[i];
                } else {
                    return 0;
                }
            }
        }
    }
    return 1;
}
    
u32 min_length(char* sequence, u32 seq_length, char* sub_sequence) {
    for (u32 i = 1; i < seq_length; i++) {
        copy_sub_sequence(sequence, i, sub_sequence);
        if (does_sub_match(sequence, seq_length, sub_sequence, i) == 1) {
            return i;
        }
    }
    return seq_length;
}

u32 part1() {
    FILE* file = fopen("input.txt", "r");

    char ch;
    u32 size = 0;
    char* sequence = malloc(20 * sizeof(char));
    char* sub_sequence = malloc(20 * sizeof(char));
    u32 lines = 4015;

    u32 total = 0;

    for (u32 i = 0; i < lines; i++) {
        while ((ch = fgetc(file)) != '\n') {
            sequence[size] = ch;
            size++;
        }
        total += min_length(sequence, size, sub_sequence);
        size = 0;
    }


    free(sequence);
    free(sub_sequence);
    
    return total;
}

u32 part2() {
    FILE* file = fopen("input.txt", "r");

    char ch;
    u32 size = 0;
    char* sequence = malloc(4015*20 * sizeof(char));
    char* sub_sequence = malloc(4015*20 * sizeof(char));
    u32 lines = 4015;

    u32 total = 0;
    
    while ((ch = fgetc(file)) != EOF) {
        if (ch != '\n') {
            sequence[size] = ch;
            size++;
        }
    }

    total += min_length(sequence, size, sub_sequence);

    free(sequence);
    free(sub_sequence);
    
    return total;
}

i32 main(void) {

    printf("%" PRIu32 "\n", part1());
    printf("%" PRIu32 "\n", part2());

}

