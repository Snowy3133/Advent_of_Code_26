
#include "base.h"
#include "arena.h"
#include "arena.c"

#define MAX_NODES 2500
#define MAX_NEIGHBOURS 4

typedef struct {
    u32 size, x, y;

    u32* neighbours;
} nodes;

static b32 has_neighbour(nodes* node, u32 neighbour) {
    for (u32 m = 0; m < node->size; m++) {
        if (node->neighbours[m] == neighbour) {
            return 1;
        }
    }
    return 0;
}

static void add_neighbour(nodes* connections, u32 node, u32 neighbour) {
    if (neighbour >= MAX_NODES) {
        fprintf(stderr, "neighbour %" PRIu32 " of node %" PRIu32 " is >= MAX_NODES\n", neighbour, node);
        exit(1);
    }
    nodes* n = &connections[node];
    if (has_neighbour(n, neighbour)) {
        return;
    }
    if (n->size >= MAX_NEIGHBOURS) {
        fprintf(stderr, "node %" PRIu32 " has more than %d neighbours, raise MAX_NEIGHBOURS\n", node, MAX_NEIGHBOURS);
        exit(1);
    }
    n->neighbours[n->size++] = neighbour;
}

static void make_undirected(nodes* connections) {
    for (u32 i = 0; i < MAX_NODES; i++) {
        for (u32 j = 0; j < connections[i].size; j++) {
            add_neighbour(connections, connections[i].neighbours[j], i);
        }
    }
}

static void print_connections(nodes* connections) {
    for (u32 i = 0; i < MAX_NODES; i++) {
        if (connections[i].size == 0) {
            continue;
        }
        printf("%" PRIu32 "-", i);
        for (u32 j = 0; j < connections[i].size; j++) {
            printf("%" PRIu32 ",", connections[i].neighbours[j]);
        }
        printf("\n");
    }
}

nodes* read_connections_from_file(memory_arena* arena) {
    FILE* fp = fopen("input.txt", "r");
    if (fp == NULL) {
        perror("input.txt");
        exit(1);
    }

    nodes* connections = PUSH_ARRAY(arena, nodes, MAX_NODES);
    for (u32 i = 0; i < MAX_NODES; i++) {
        connections[i].size = 0;
        connections[i].neighbours = PUSH_ARRAY(arena, u32, MAX_NEIGHBOURS);
    }

    int ch = fgetc(fp);                 
    while (ch != EOF) {
        u32 index = 0;                  
        while (ch >= '0' && ch <= '9') {
            index = index * 10 + (u32)(ch - '0');
            ch = fgetc(fp);
        }

        if (ch != '-' || index >= MAX_NODES) {
            while (ch != '\n' && ch != EOF) ch = fgetc(fp);
            ch = fgetc(fp);
            continue;
        }
        ch = fgetc(fp);         

        u32 num = 0;
        u32 digits = 0;
        while (ch != '\n' && ch != EOF) {
            if (ch >= '0' && ch <= '9') {
                num = num * 10 + (u32)(ch - '0');
                digits++;
            } else if (ch == ',') {
                if (digits > 0) add_neighbour(connections, index, num);
                num = 0;
                digits = 0;
            }                       
            ch = fgetc(fp);
        }
        if (digits > 0) add_neighbour(connections, index, num); 

        ch = fgetc(fp);
    }

    fclose(fp);
    return connections;
}

void get_corners(nodes* connections, nodes** corners) {
    u32 size = 0;
    for (u32 i = 0; i < MAX_NODES; i++) {
        if (connections[i].size == 2) {
            corners[size] = &connections[i];
            size++;
        }
    }
}

void copy_array(u32* a, u32* b, u32 size) {
    for (u32 i = 0; i < size; i++) {
        a[i] = b[i];
    }
}


u32 part1(nodes* connections) {

    u32 middle = 0;

    nodes* corners[4];

    get_corners(connections, corners);

    u32 seen_nodes[MAX_NODES] = {0};
    u32 seen_nodes_old[MAX_NODES];

    for (u32 i = 0; i < 4; i++) {
        seen_nodes[corners[i] - connections] = (1u << i);
    }

    nodes* current_node;

    while (!middle) {
        copy_array(seen_nodes_old, seen_nodes, MAX_NODES);
        for (u32 i = 0; i < MAX_NODES; i++) {
            if (seen_nodes_old[i] == 0) continue;
            if (connections[i].size == 0) continue;

            current_node = &connections[i];

            for (u32 j = 0; j < current_node->size; j++) {
                u32 nb = current_node->neighbours[j];

                if ((seen_nodes[nb] | seen_nodes_old[i]) == seen_nodes[nb]) continue;

                seen_nodes[nb] |= seen_nodes[i];

                if (seen_nodes[current_node->neighbours[j]] == 15) {
                    middle = current_node->neighbours[j];
                }
            }
        }
    }


    return middle;
}

#define NO_NODE ((u32)-1)

u32 find_mid_point_of_nodes(nodes* connections, nodes** start_nodes, u32 amount_of_start_nodes) {

    u32 middle = NO_NODE;
    u32 full = (1u << amount_of_start_nodes) - 1;
    u32 changed = 1;

    u32 seen_nodes[MAX_NODES] = {0};
    u32 seen_nodes_old[MAX_NODES];

    for (u32 i = 0; i < amount_of_start_nodes; i++) {
        seen_nodes[start_nodes[i] - connections] |= (1u << i);
    }

    nodes* current_node;

   
    while (middle == NO_NODE && changed) {
        changed = 0;

        copy_array(seen_nodes_old, seen_nodes, MAX_NODES);
        for (u32 i = 0; i < MAX_NODES; i++) {
            if (seen_nodes_old[i] == 0) continue;
            if (connections[i].size == 0) continue;

            current_node = &connections[i];

            for (u32 j = 0; j < current_node->size; j++) {
                u32 nb = current_node->neighbours[j];

                if ((seen_nodes[nb] | seen_nodes_old[i]) == seen_nodes[nb]) continue;

                
                    seen_nodes[nb] |= seen_nodes_old[i];
                    changed = 1;


                if (seen_nodes[nb] == full && middle == NO_NODE) {
                    middle = nb;
                }
            }
        }
    }


    return middle;
}

void copy_int_array(i32* a, i32* b, u32 size) {
    for (u32 i = 0; i < size; i++) {
        a[i] = b[i];
    }
}

u32 bfs(nodes* connections, u32 start, i32* distances) {
    
    for (u32 i = 0; i < MAX_NODES; i++) {
        distances[i] = -1;
    }


    i32 distances_old[MAX_NODES];

    distances[start] = 0;

    nodes* node;
    u32 changes = 1;

    while (changes != 0) {
        changes = 0;
        copy_int_array(distances_old, distances, MAX_NODES);
        for (u32 i = 0; i < MAX_NODES; i++) {
            node = &connections[i];
            if (distances_old[i] != -1) {
                for (u32 j = 0; j < node->size; j++) {
                    u32 connected_node = node->neighbours[j];

                    if (distances[connected_node] != -1) continue;
                    
                    distances[connected_node] = distances[i] + 1;
                    changes++;
                }
            }
        }
    }
    for (u32 i = 0; i < MAX_NODES; i++) {
        if (distances[i] == -1 && (&connections[i])->size != 0) {
            return 0;
        }
    }

    return 1;

}


void get_corners_index(nodes* connections, u32* corners) {
    u32 size = 0;
    for (u32 i = 0; i < MAX_NODES; i++) {
        if (connections[i].size == 2) {
            corners[size] = i;
            size++;
        }
    }
}


void orient_position(u32 swap, i32 flip_x, i32 flip_y, i32 row, i32 col, i32* x, i32* y) {
    if (swap) {
        *x = col * flip_x;
        *y = row * flip_y;
    } else {
        *x = row * flip_x;
        *y = col * flip_y;
    }
}


void part2(nodes* connections) {
    
    u32 corners[4];

    get_corners_index(connections, corners);

    i32 distances[4][MAX_NODES];

    for (u32 i = 0; i < 4; i++) {
        bfs(connections, corners[i], distances[i]);
    }

    // Get two adjacent corners
    i32 min = INT32_MAX;
    u32 min_index = NO_NODE;

    for (u32 i = 1; i < 4; i++) {
        i32 d = distances[0][corners[i]];
        if (d != -1 && d < min) {
            min = d;
            min_index = i;
        }
    }

    u32 grid[200][200];

    u32 a = 0;
    u32 b = min_index;
    i32 distance_a_to_b = min;
    i32 distance_to_a;
    i32 distance_to_b;
    u32 d_total;
    u32 row;
    u32 col;
    nodes* node;

    // Making the grid where a is the top left corner and b is the top right
    for (u32 i = 0; i < MAX_NODES; i++) {
        distance_to_a = distances[a][i];

        if (distance_to_a == -1) continue;

        distance_to_b = distances[b][i];
    
        d_total = distance_to_a + distance_to_b;

        row = (u32) (d_total - distance_a_to_b) / 2;
        col = (u32) distance_to_a - row;

        grid[row][col] = i;

        node = &connections[i];
        node->x = row;
        node->y = col;

    }

    // Where lights 1, 2 and 3 have to end up
    u32 ids[3] = {1, 2, 3};
    i32 target_x[3] = {47, 29, 56};
    i32 target_y[3] = {30, 59, 35};

    i32 signs[2] = {1, -1};
    i32 flip_x;
    i32 flip_y;
    i32 x;
    i32 y;
    i32 shift_x;
    i32 shift_y;
    u32 matches;

    // Try every rotation/flip until lights 1, 2 and 3 all land in the right place
    for (u32 swap = 0; swap < 2; swap++) {
        for (u32 sx = 0; sx < 2; sx++) {
            for (u32 sy = 0; sy < 2; sy++) {
                flip_x = signs[sx];
                flip_y = signs[sy];

                // Work out the shift that puts light 1 in place
                node = &connections[ids[0]];
                orient_position(swap, flip_x, flip_y, (i32) node->x, (i32) node->y, &x, &y);
                shift_x = target_x[0] - x;
                shift_y = target_y[0] - y;

                // Check the same shift also puts lights 2 and 3 in place
                matches = 1;
                for (u32 i = 1; i < 3; i++) {
                    node = &connections[ids[i]];
                    orient_position(swap, flip_x, flip_y, (i32) node->x, (i32) node->y, &x, &y);
                    if (x + shift_x != target_x[i] || y + shift_y != target_y[i]) {
                        matches = 0;
                    }
                }

                if (!matches) continue;

                node = &connections[2026];
                orient_position(swap, flip_x, flip_y, (i32) node->x, (i32) node->y, &x, &y);
                printf("%" PRId32 ",%" PRId32 "\n", x + shift_x, y + shift_y);
            }
        }
    }
}



i32 main(void) {
    memory_arena* arena = arena_create(MiB(100));

    nodes* connections = read_connections_from_file(arena);
    make_undirected(connections);

    printf("%" PRIu32 "\n", part1(connections));
    part2(connections);

    arena_destroy(arena);
    return 0;
}
