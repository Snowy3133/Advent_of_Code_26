
#include "base.h"
#include "arena.h"
#include "arena.c"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>

//================================================================================================================
//                          Part 1
//================================================================================================================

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
    memcpy(v->name, name, strlen(name) + 1);
    t->slots[i] = v;
    return v;
}

static void read_input(memory_arena* arena, var_table* t, const char* path) {
    FILE* fp = fopen(path, "r");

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

//================================================================================================================
//                  Part 2 uses a different aproach
//================================================================================================================

#define MAT_ROWS 1024
#define MAT_COLS 1024

typedef struct {
    char name[MAX_NAME];
    u32 index;
    u32 has_index;
} lookup_data;

typedef struct {
    u32 count;
    lookup_data** slots;
} lookup;

typedef struct {
    u32 rows, cols, max_rows, max_cols;
    u32* row_vars; u32* col_vars; 
    f64* data;
} matrix;

static lookup_data* get_index(memory_arena* arena, lookup* t, const char* name) {
    u32 i = hash_name(name) & (TABLE_SIZE - 1);
    while (t->slots[i]) {
        if (strcmp(t->slots[i]->name, name) == 0) return t->slots[i];
        i = (i + 1) & (TABLE_SIZE - 1);
    }
    if (++t->count > TABLE_SIZE / 2) { fprintf(stderr, "too many names; raise TABLE_SIZE\n"); exit(1); }

    lookup_data* data = PUSH_STRUCT(arena, lookup_data);
    if (!data) { fprintf(stderr, "arena out of memory\n"); exit(1); }
    memset(data, 0, sizeof *data);
    memcpy(data->name, name, strlen(name) + 1);
    data->has_index = 0;
    t->slots[i] = data;
    return data;
}

static void read_input_to_matrix(memory_arena* arena, lookup* t, matrix* x_mat, matrix* y_mat, const char* path) {
    FILE* fp = fopen(path, "r");

    char line[256];
    u32 line_no = 0;
    while (fgets(line, sizeof line, fp)) {
        line_no++;
        char name[MAX_NAME], a[MAX_NAME], b[MAX_NAME];
        long long x, y;

        if (sscanf(line, "%31s is at %lld,%lld", name, &x, &y) == 3) {
            lookup_data* data = get_index(arena, t, name);
            if (data->has_index == 0) {
                data->index = x_mat->cols;
                x_mat->cols++;
                y_mat->cols++;
                data->has_index = 1;
            }
            x_mat->data[data->index + x_mat->max_cols * x_mat->rows] = 1;
            x_mat->col_vars[data->index] += 1;
            x_mat->data[x_mat->max_cols * x_mat->rows] = x;
            x_mat->row_vars[x_mat->rows] = 1;
            x_mat->rows++;

            y_mat->data[data->index + y_mat->max_cols * y_mat->rows] = 1;
            y_mat->col_vars[data->index] += 1;
            y_mat->data[y_mat->max_cols * y_mat->rows] = y;
            y_mat->row_vars[y_mat->rows] = 1;
            y_mat->rows++;

        } else if (sscanf(line, "%31s is between %31s and %31s", name, a, b) == 3) {
            lookup_data* data = get_index(arena, t, name);
            if (data->has_index == 0) {
                data->index = x_mat->cols;
                x_mat->cols++;
                y_mat->cols++;
                data->has_index = 1;
            }

            lookup_data* data_a = get_index(arena, t, a);
            if (data_a->has_index == 0) {
                data_a->index = x_mat->cols;
                x_mat->cols++;
                y_mat->cols++;
                data_a->has_index = 1;
            }

            lookup_data* data_b = get_index(arena, t, b);
            if (data_b->has_index == 0) {
                data_b->index = x_mat->cols;
                x_mat->cols++;
                y_mat->cols++;
                data_b->has_index = 1;
            }

            x_mat->data[data->index + x_mat->max_cols * x_mat->rows] = 2;
            x_mat->col_vars[data->index] += 1;
            x_mat->data[data_a->index + x_mat->max_cols * x_mat->rows] += -1;
            x_mat->col_vars[data_a->index] += 1;
            x_mat->data[data_b->index + x_mat->max_cols * x_mat->rows] += -1;
            x_mat->col_vars[data_b->index] += 1;
            x_mat->data[x_mat->max_cols * x_mat->rows] = 0;
            x_mat->row_vars[x_mat->rows] = 3;
            x_mat->rows++;

            y_mat->data[data->index + y_mat->max_cols * y_mat->rows] = 2;
            y_mat->col_vars[data->index] += 1;
            y_mat->data[data_a->index + y_mat->max_cols * y_mat->rows] += -1;
            y_mat->col_vars[data_a->index] += 1;
            y_mat->data[data_b->index + y_mat->max_cols * y_mat->rows] += -1;
            y_mat->col_vars[data_b->index] += 1;
            y_mat->data[y_mat->max_cols * y_mat->rows] = 0;
            y_mat->row_vars[y_mat->rows] = 3;
            y_mat->rows++;
            

        } else if (sscanf(line, "%31s is %lld, %lld from %31s", name, &x, &y, a) == 4) {
            lookup_data* data = get_index(arena, t, name);
            if (data->has_index == 0) {
                data->index = x_mat->cols;
                x_mat->cols++;
                y_mat->cols++;
                data->has_index = 1;
            }

            lookup_data* data_a = get_index(arena, t, a);
            if (data_a->has_index == 0) {
                data_a->index = x_mat->cols;
                x_mat->cols++;
                y_mat->cols++;
                data_a->has_index = 1;
            }

            x_mat->data[data->index + x_mat->max_cols * x_mat->rows] = 1;
            x_mat->col_vars[data->index] += 1;
            x_mat->data[data_a->index + x_mat->max_cols * x_mat->rows] = -1;
            x_mat->col_vars[data_a->index] += 1;
            x_mat->data[x_mat->max_cols * x_mat->rows] = x;
            x_mat->row_vars[x_mat->rows] = 2;
            x_mat->rows++;

            y_mat->data[data->index + y_mat->max_cols * y_mat->rows] = 1;
            y_mat->col_vars[data->index] += 1;
            y_mat->data[data_a->index + y_mat->max_cols * y_mat->rows] = -1;
            y_mat->col_vars[data_a->index] += 1;
            y_mat->data[y_mat->max_cols * y_mat->rows] = y;
            y_mat->row_vars[y_mat->rows] = 2;
            y_mat->rows++;
            

        } else if (strspn(line, " \t\r\n") != strlen(line)) {
            fprintf(stderr, "line %u: couldn't parse: %s", line_no, line);
        }
    }
    fclose(fp);
}

static void setup_mat(memory_arena* arena, matrix* mat) {
    mat->row_vars = PUSH_ARRAY(arena, u32, MAT_ROWS);
    mat->col_vars = PUSH_ARRAY(arena, u32, MAT_COLS);
    mat->max_rows = MAT_ROWS;
    mat->max_cols = MAT_COLS;
    mat->cols = 1;
    mat->rows = 0;
    mat->data = PUSH_ARRAY(arena, f64, MAT_ROWS * MAT_COLS);

}

static void scale_row(matrix* mat, u32 row, f64 scale) {
    for (u32 col = 0; col < mat->cols; col++) {
        mat->data[col + row * mat->max_cols] *= scale;
    }
}

static void add_row_a_to_b(matrix* mat, u32 row_a, u32 row_b) {
    if (row_a == row_b) return;

    for (u32 col = 0; col < mat->cols; col++) {
        mat->data[col + mat->max_cols * row_b] += mat->data[col + mat->max_cols * row_a];
    }
}

static void swap_rows(matrix* mat, u32 row_a, u32 row_b) {
    if (row_a == row_b) return;

    for (u32 col = 0; col < mat->cols; col++) {
        f64 temp = mat->data[col + mat->max_cols * row_a];
        mat->data[col + mat->max_cols * row_a] = mat->data[col + mat->max_cols * row_b];
        mat->data[col + mat->max_cols * row_b] = temp;
    }
}

#define EPS 1e-9

static void add_scaled_row(matrix* mat, u32 src, u32 dst, f64 factor) {
    for (u32 col = 0; col < mat->cols; col++) {
        mat->data[col + mat->max_cols * dst] += factor * mat->data[col + mat->max_cols * src];
    }
}

static u32 convert_to_row_echelon_form(matrix* mat) {
    u32 pivot_row = 0;
    for (u32 col = 1; col < mat->cols && pivot_row < mat->rows; col++) {
        u32 best = pivot_row;
        for (u32 row = pivot_row + 1; row < mat->rows; row++) {
            if (fabs(mat->data[col + mat->max_cols * row]) >
                fabs(mat->data[col + mat->max_cols * best])) best = row;
        }
        if (fabs(mat->data[col + mat->max_cols * best]) < EPS) continue;

        swap_rows(mat, pivot_row, best);
        f64 pivot = mat->data[col + mat->max_cols * pivot_row];

        for (u32 row = pivot_row + 1; row < mat->rows; row++) {
            f64 val = mat->data[col + mat->max_cols * row];
            if (fabs(val) < EPS) continue;
            add_scaled_row(mat, pivot_row, row, -val / pivot);
            mat->data[col + mat->max_cols * row] = 0.0;
        }
        pivot_row++;
    }
    return pivot_row;
}


static u32 convert_to_reduced_row_echelon_form(matrix* mat) {
    u32 rank = convert_to_row_echelon_form(mat);

    for (u32 pivot_row = rank; pivot_row-- > 0;) {

        u32 pivot_col = 1;
        while (fabs(mat->data[pivot_col + mat->max_cols * pivot_row]) < EPS) {
            mat->data[pivot_col + mat->max_cols * pivot_row] = 0.0;
            pivot_col++;
        }

        f64 pivot = mat->data[pivot_col + mat->max_cols * pivot_row];
        scale_row(mat, pivot_row, 1.0 / pivot);
        mat->data[pivot_col + mat->max_cols * pivot_row] = 1.0;

        for (u32 row = 0; row < pivot_row; row++) {
            f64 val = mat->data[pivot_col + mat->max_cols * row];
            if (fabs(val) >= EPS) add_scaled_row(mat, pivot_row, row, -val);
            mat->data[pivot_col + mat->max_cols * row] = 0.0;
        }
    }
    return rank;
}


static void print_mat(matrix* mat) {
    printf("\n");
    for (u32 row = 0; row < mat->rows; row++) {
        for (u32 col = 0; col < mat->cols; col++) {
            f64 num = mat->data[col + row * mat->max_cols];
            printf(col == 0 ? "%7.1f" : "%5.1f", num);
        }
        printf("\n");
    }
    printf("\n");
}

f64 get_coord(memory_arena* arena, matrix* mat, lookup* t, const char* name) {
    lookup_data* val = get_index(arena, t, name);
    u32 col = val->index;

    for (u32 row = 0; row < mat->rows; row++) {
        if (fabs(mat->data[col + row * mat->max_rows]) > EPS) return mat->data[row * mat->max_rows];
    }
    return 0.0f;
}

static void part2(memory_arena* arena) {
    matrix* x_mat = PUSH_STRUCT(arena, matrix);
    setup_mat(arena, x_mat);

    matrix* y_mat = PUSH_STRUCT(arena, matrix);
    setup_mat(arena, y_mat);

    lookup* t = PUSH_STRUCT(arena, lookup);
    t->slots = PUSH_ARRAY_NOT_ZEROED(arena, lookup_data*, TABLE_SIZE);
    memset(t->slots, 0, TABLE_SIZE * sizeof(lookup_data*));
    
    read_input_to_matrix(arena, t, x_mat, y_mat, "input.txt");

    convert_to_reduced_row_echelon_form(x_mat);
    f64 x = get_coord(arena, x_mat, t, "X");
    convert_to_reduced_row_echelon_form(y_mat);
    f64 y = get_coord(arena, y_mat, t, "X");

    printf("%.0f,%.0f\n", x, y);

}



i32 main(void) {
    memory_arena* arena = arena_create(MiB(16));

    var_table table = {0};
    table.slots = PUSH_ARRAY_NOT_ZEROED(arena, var*, TABLE_SIZE);

    memset(table.slots, 0, TABLE_SIZE * sizeof(var*));

    read_input(arena, &table, "input.txt");
    part1(arena, &table);

    arena_destroy(arena);

    arena = arena_create(MiB(25));

    part2(arena);

    arena_destroy(arena);

    return 0;
}
