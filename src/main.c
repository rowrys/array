
#include "include/array_impls.h"
#include <stdio.h>
#include <stdlib.h>

int
main(void) {
	t_array_i32* test = array_init_i32(10);
	for (size_t i = 0; i < 10; ++i) {
		if (array_push_i32(test, i)) {
			printf("failed to push at %lu\n", i);
			break ;
		}
	}
	array_destoy_i32(test);
	return (0);
}
