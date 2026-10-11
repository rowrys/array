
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
	t_array_i32* test = array_init_i32(5);
	array_state(test);
	array_push_i32(test, 0);
	array_push_i32(test, 1);
	array_push_i32(test, 2);
	array_insert_i32(test, 0, -1);
	array_insert_i32(test, array_size_i32(test), 3);
	array_state(test);
	array_display(test);
	array_destoy_i32(test);
	return (0);
}
