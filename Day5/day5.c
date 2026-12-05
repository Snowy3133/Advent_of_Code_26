
#include "base.h"

//=============================================================================================
//              Generic functions that can be customised for any microwave button
//=============================================================================================

typedef struct vars{
    u32 a, b;
    u32 (*op) (u32, struct vars*); 
} vars;


// [A]
u32 append_a(u32 num, vars* var) {
    num *= 10;
    num += var->a;
    
    return num;
}

// [A*]
u32 multiply_by_a(u32 num, vars* var) {
    num *= var->a;
    
    return num;
}

// [/A]
u32 divide_by_a(u32 num, vars* var) {
    num /= var->a;

    return num;
}

// [A->B];
u32 replace_a_with_b(u32 num, vars* var) {
    u32 temp = num;
    u32 count = 1;

    do {
        if (temp % 10 == var->a) {
            num = num - (var->a * count) + (var->b * count);
        }
        temp /= 10;
        count *= 10;
    } while (temp != 0);

    return num;
}

// [oct]
u32 to_oct(u32 num, vars* var) {
    u32 result = 0;
    u32 count = 1;

    while (num !=0) {
        result += (num % 8) * count;
        count *= 10;
        num /= 8;
    }

    return result;
}

// [bksp]
u32 remove_last(u32 num, vars* var) {
    num /= 10;

    return num;
}

u32 do_nothing(u32 num, vars* var) {
    return num;
}

//=============================================================================================
//              Read inputs from file and store all the appropriate functions
//=============================================================================================


vars* assign_function(FILE* fp) {
    int ch = fgetc(fp);
    int next_ch;
    vars* var = malloc(sizeof *var);
    var->a = 0;
    var->b = 0;

    switch (ch) {
        case 'o':
            var->op = to_oct;
            break;

        case 'b':
            var->op = remove_last;
            break;

        case '*':                              // [*A]
            var->a = fgetc(fp) - '0';
            var->op = multiply_by_a;
            break;

        case '/':                              // [/A]
            var->a = fgetc(fp) - '0';
            var->op = divide_by_a;
            break;

        default:                               // starts with a digit
            next_ch = fgetc(fp);
            if (next_ch == ']') {              // [A]
                var->a = ch - '0';
                var->op = append_a;
            } else if (next_ch == '*') {       // [A*]
                var->a = ch - '0';
                var->op = multiply_by_a;
            } else {                           // [A->B]
                fgetc(fp);      
                var->a = ch - '0';
                var->b = fgetc(fp) - '0';
                var->op = replace_a_with_b;
            }
            break;
    }
    return var;
}

u32 get_buttons_from_file(vars** buttons) {

    u32 size = 0;

    FILE* fp = fopen("input.txt", "r");

    i32 ch = fgetc(fp);

    while (ch != EOF) {
        if (ch == '[') {
           buttons[size] = assign_function(fp);
           size++;
        }
        ch = fgetc(fp);
    }
    
    fclose(fp);
    
    vars* var = malloc(sizeof *var);
    var->a = 0;
    var->b = 0;
    var->op = do_nothing;
    buttons[size] = var;
    size++;

    return size;
}

//=============================================================================================
//              DFS for part 1 with a button limit and flood with a number limit for part 2
//=============================================================================================


u32 backtrack(u32 num, u32 count, u32 max, vars** buttons, u32 size, u32 seen_nums[]) {
    
    if (num >= 1000) {
        return 0;
    }

    if (count >= max) {
        if (seen_nums[num] == 0) {
            seen_nums[num] = 1;
            return num;
        } else {
            return 0;
        }
    }
     
    u32 total = 0;

    for (u32 i = 0; i < size; i++) {
        total += backtrack(buttons[i]->op(num, buttons[i]), count + 1, max, buttons, size, seen_nums);
    }

    return total;
}


u32 flood(u32 num, vars** buttons, u32 size, u32 seen_nums[]) {
    if (num >= 10000) {
        return 0;
    }

    if (seen_nums[num] == 1) {
        return 0;
    }

    seen_nums[num] = 1;
    u32 total = num;

    for (u32 i = 0; i < size; i++) {
        total += flood(buttons[i]->op(num, buttons[i]), buttons, size, seen_nums);
    }

    return total;
}

//=============================================================================================
//              Part 1 and part 2 solutions
//=============================================================================================


u32 part1() {

    vars** buttons = malloc(sizeof(vars*) * 20);
    u32 size = get_buttons_from_file(buttons);

    u32 seen_nums[1000] = {0};

    u32 result = backtrack(0, 0, 3, buttons, size, seen_nums);

    for (u32 i = 0; i < size; i++) {
        free(buttons[i]);
    }
    free(buttons);

    return result;
}

u32 part2() {

    vars** buttons = malloc(sizeof(vars*) * 20);
    u32 size = get_buttons_from_file(buttons);

    u32 seen_nums[10000] = {0};

    u32 result = flood(0, buttons, size, seen_nums);
    
    free(buttons);

    return result;
}

i32 main(void) {
    
    printf("%" PRIu32 "\n", part1());
    printf("%" PRIu32 "\n", part2());

    return 0;
}




