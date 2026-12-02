
#include "base.h"
#include <stdio.h>
#include <inttypes.h>

u32 part1() {
	u32 r_distance[123] = {['o'] = 1, ['y'] = 2, ['g'] = 3, ['b'] = 4, ['v'] = 5, ['r'] = 6}; //Only works for C99 or above
	u32 o_distance[123] = {['o'] = 6, ['y'] = 1, ['g'] = 2, ['b'] = 3, ['v'] = 4, ['r'] = 5};
	u32 y_distance[123] = {['o'] = 5, ['y'] = 6, ['g'] = 1, ['b'] = 2, ['v'] = 3, ['r'] = 4};
	u32 g_distance[123] = {['o'] = 4, ['y'] = 5, ['g'] = 6, ['b'] = 1, ['v'] = 2, ['r'] = 3};
	u32 b_distance[123] = {['o'] = 3, ['y'] = 4, ['g'] = 5, ['b'] = 6, ['v'] = 1, ['r'] = 2};
	u32 v_distance[123] = {['o'] = 2, ['y'] = 3, ['g'] = 4, ['b'] = 5, ['v'] = 6, ['r'] = 1};

	u32* lookup[123] = {['r'] = r_distance, ['o'] = o_distance, ['y'] = y_distance, ['g'] = g_distance, ['b'] = b_distance, ['v'] = v_distance};

	char ch;
	char prev_ch = 'r';

	u32 distance = 0;

	FILE *file = fopen("input.txt", "r");
	
	while ((ch = fgetc(file)) != EOF) {
		distance += (lookup[prev_ch])[ch];
		prev_ch = ch;
	}

	return distance;

}

u32 part2() {
	u32 amount_lookup[123] = {['r'] = 0, ['o'] = 0, ['y'] = 0, ['g'] = 0, ['b'] = 0, ['v'] = 0};

	FILE *file = fopen("input.txt", "r");
	char ch;

	while ((ch = fgetc(file)) != EOF) {
		amount_lookup[ch]++;
	}

	u32 r_distance = amount_lookup['r'] == 0 ? -1 : amount_lookup['r']*6 + 5;
	u32 o_distance = amount_lookup['o'] == 0 ? -1 : (amount_lookup['o']-1)*6 + 5;
	u32 y_distance = amount_lookup['y'] == 0 ? -1 : (amount_lookup['y']-1)*6 + 5;
	u32 g_distance = amount_lookup['g'] == 0 ? -1 : (amount_lookup['g']-1)*6 + 5; 
	u32 b_distance = amount_lookup['b'] == 0 ? -1 : (amount_lookup['b']-1)*6 + 5;
	u32 v_distance = amount_lookup['v'] == 0 ? -1 : (amount_lookup['v']-1)*6;

	return r_distance + o_distance + y_distance + g_distance + b_distance + v_distance;

}

int main() {
	
	printf("%" PRIu32 "\n", part1());
	printf("%" PRIu32 "\n", part2());
	

	return 0;
}

