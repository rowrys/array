
#include "include/array_impls.h"
#include <stdio.h>
#include <stdlib.h>

void
array_state(t_array_i32* test) {
	printf("count{%lu}\n", array_size_i32(test));
	printf("capacity{%lu}\n", array_capacity_i32(test));
	printf("\n");
}

int
main(void) {
	t_array_i32* test = array_init_i32(20);
	for (size_t i = 0; i < 24; ++i) {
		if (array_push_i32(test, i)) {
			printf("failed to push at %lu\n", i);
			break ;
		}
	}
	array_state(test);

	array_fit_i32(test);
	array_state(test);

	for (size_t i = 0; i < 21; ++i) {
		if (array_pop_i32(test)) {
			printf("failed to push at %lu\n", i);
			break ;
		}
	}
	array_state(test);

	array_destoy_i32(test);
	return (0);
}
