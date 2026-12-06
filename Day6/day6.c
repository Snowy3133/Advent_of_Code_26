

#include "base.h"
#include "arena.h"
#include "arena.c"

#define MAX_NODES 2500
#define MAX_NEIGHBOURS 4

typedef struct {
    u32 size;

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


u32 part2(nodes* connections) {
    



    return 0;
}



i32 main(void) {
    memory_arena* arena = arena_create(MiB(100));

    nodes* connections = read_connections_from_file(arena);
    make_undirected(connections);
    print_connections(connections); 

    printf("%" PRIu32 "\n", part1(connections));
    printf("%" PRIu32 "\n", part2(connections));

    arena_destroy(arena);
    return 0;
}


