#include "../include/array_impls.h"
#include <stddef.h>
#include <stdio.h>

void
array_state(t_array_i32* test) {
	printf("count{%lu}\n", array_size_i32(test));
	printf("capacity{%lu}\n", array_capacity_i32(test));
	printf("\n");
}

void
array_display(t_array_i32* array) {
	for (size_t i = 0; i < array_size_i32(array); i++)
		printf("{%d}\n", array_get_i32(array, i));
	printf("\n");
}

void
array_display_struct(t_array_vec* array) {
	for (size_t i = 0; i < array_size_vec(array); i++)
		printf("x{%d}, y{%d}\n", array_get_vec(array, i).x, array_get_vec(array, i).y);
	printf("\n");
}


int
main(void) {
	t_array_i32* test = array_init_i32(30);
	for (size_t i = 0; i < 30; i++)
		array_push_i32(test, i);
	array_pop_i32(test);
	array_display(test);
	array_erase_range_i32(test, 0, array_size_i32(test));
	array_display(test);
	// array_check_sub_mem_i32(test);
	array_destoy_i32(test);

	t_array_vec* vec = array_init_vec(10);
	for (size_t i = 0; i < 30; i++)
		array_push_vec(vec, (t_vec){.x=10, .y=20});
	array_pop_vec(vec);
	array_display_struct(vec);
	array_erase_range_vec(vec, 0, array_size_vec(vec));
	array_display_struct(vec);
	array_destoy_vec(vec);
	return (0);
}
