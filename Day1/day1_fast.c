
#include "base.h"
#include <stdio.h>
#include <inttypes.h>

// About 5x faster then my python approach in testing
// The biggest improvement would probably come from the reading from file section
// So that is what i'll look into for tommorow
u64 part1() {
	FILE *file = fopen("input.txt", "r");

	u64 count[1000] = {0};

	char line[5];

	while (fgets(line, sizeof(line), file)) {
		u64 num = atoi(line);

		count[num] += 1;
	}
	
	u64 low = 0;
	u64 low_id = 0;
	u64 mid = 0;
	u64 mid_id = 0;
	u64 high = 0;
	u64 high_id = 0;
	u64 temp = 0;

	for (u64 i = 100; i < 1000; i++) {
		if (count[i] > low) {
			low = count[i];
			low_id = i;
			if (low > mid) {
				temp = low;
				low = mid;
				mid = temp;

				temp = low_id;
				low_id = mid_id;
				mid_id = temp;

				if (mid > high) {
					temp = mid;
					mid = high;
					high = temp;

					temp = mid_id;
					mid_id = high_id;
					high_id = temp;
				}
			}
		}

	}

	u64 result = low_id * mid_id * high_id;

	return result;
}

int main() {

	printf("%" PRIu64 "\n", part1());

	return 0;
}

