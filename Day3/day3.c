
#include "base.h"
#include "arena.h"
#include "arena.c"


//------------------------------
//      Matrix type and funcs
//------------------------------

typedef struct{
    u32 rows, cols;

    char* data;
} matrix;

matrix* create_matrix(memory_arena* arena, u32 rows, u32 cols) {
    matrix* mat = PUSH_STRUCT(arena, matrix);

    mat->rows = rows;
    mat->cols = cols;

    mat->data = PUSH_ARRAY_NOT_ZEROED(arena, char, (u64)rows*cols);
  
    return mat;
}

matrix* load_matrix(memory_arena* arena, u32 rows, u32 cols, const char* file_name) {
    cols++; //Need one more col because of the new line chatacter in the text file

    matrix* mat = create_matrix(arena, rows, cols);

    FILE* file = fopen(file_name, "rb");

    u64 size = (u64) rows * cols;
    u64 read = fread(mat->data, sizeof(char), size, file);

    if (size != read) {
        printf("Read failed");
        return NULL;
    }

    return mat;
}

void print_matrix(matrix* mat) {
    for (u32 row = 0; row < mat->rows; row++) {
        for (u32 col = 0; col < mat->cols; col++) {
            printf("%c", mat->data[col + mat->cols * row]);
        }
    }
}


//------------------------------
//      Part 1 helpers
//------------------------------

u32 get_amount_of_squares_connected_to_tree(matrix* mat, u32 start_row, u32 start_col) {
    u32 cols_traveled = 1;
    u32 squares = 0;

    for (u32 col = start_col + 1; col < mat->cols; col++) {
        char top_right_corner = mat->data[col + mat->cols * start_row];
        if (top_right_corner == '#') {
            if ((start_row + cols_traveled) >= mat->rows) {
                break;
            }
            char bottom_right_corner = mat->data[col + (mat->cols * (start_row + cols_traveled))];
            char bottom_left_corner = mat->data[start_col + (mat->cols * (start_row + cols_traveled))];
            if (bottom_right_corner == '#' && bottom_left_corner == '#') {
                squares++;
            }
        }
        cols_traveled++;
    }
    return squares;
}


//------------------------------
//      Part 1 soultion
//------------------------------

u32 part1(matrix* mat) {
    
    u32 total_squares = 0;
    
    for (u32 row = 0; row < mat->rows; row++) {
        for (u32 col = 0; col < mat->cols; col++) {
            char current = mat->data[col + mat->cols * row];
            if (current == '#') {
                total_squares += get_amount_of_squares_connected_to_tree(mat, row, col);
            }
        }
    }

    return total_squares;
}

//------------------------------
//      Part 2 helpers
//------------------------------

u32 get_amount_of_squares_connected_to_tree_with_rotation(matrix* mat, u32 start_row, u32 start_col) {
    u32 cols_traveled = 1;
    u32 rows_traveled = 0;
    u32 squares = 0;

    for (u32 row = start_row; row < mat->rows; row++) {
        for (u32 col = start_col + 1; col < mat->cols; col++) {
            char top_right_corner = mat->data[col + mat->cols * row];
            if (top_right_corner == '#') {
                if (row + cols_traveled >= mat->rows) {
                    break;
                }
                char bottom_right_corner = mat->data[(col - rows_traveled) + (mat->cols * (row + cols_traveled))];
                if (start_col < rows_traveled) {
                    continue;
                }
                char bottom_left_corner = mat->data[(start_col - rows_traveled) + (mat->cols * (start_row + cols_traveled))];
                if (bottom_right_corner == '#' && bottom_left_corner == '#') {
                    squares++;
                }
            }
            cols_traveled++;
        }
        cols_traveled = 1;
        rows_traveled++;
    }

    return squares;
}
//------------------------------
//      Part 2 solution
//------------------------------

u32 part2(matrix* mat) {
    
    u32 total_squares = 0;
    
    for (u32 row = 0; row < mat->rows; row++) {
        for (u32 col = 0; col < mat->cols; col++) {
            char current = mat->data[col + mat->cols * row];
            if (current == '#') {
                total_squares += get_amount_of_squares_connected_to_tree_with_rotation(mat, row, col);
            }
        }
    }

    return total_squares;
}

i32 main() {
    memory_arena* arena = arena_create(MiB(100));
    matrix* mat = load_matrix(arena, 141, 141, "input.txt");

    printf("%" PRIu32 "\n", part1(mat));
	printf("%" PRIu32 "\n", part2(mat));

    arena_destroy(arena);

    return 0;

}
