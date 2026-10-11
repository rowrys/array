
#include "include/array_impls.h"
#include <stddef.h>
#include <stdio.h>

void
array_state(t_array_i32* test) {
	printf("count{%lu}\n", array_size_i32(test));
	printf("capacity{%lu}\n", array_capacity_i32(test));
	printf("\n");
}

void
array_display(t_array_i32* test) {
	for (size_t i = 0; i < array_size_i32(test); i++) {
		printf("%d\n", array_get_i32(test, i));
	}
	printf("\n");
}

int
main(void) {
	int sdf[] = {0, 1, 2, 3, 4, 5};
	
	t_array_i32* test = array_init_i32(20);

	array_push_i32(test, -2);
	array_push_i32(test, -1);
	array_insert_range_i32(test, 1, sdf, 6);
	array_state(test);
	array_display(test);
	array_destoy_i32(test);
	return (0);
}
