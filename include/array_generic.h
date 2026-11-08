#ifndef ARRAY_POSTFIX
# error ARRAY_POSTFIX undefined
#endif
#ifndef ARRAY_TYPE
# error ARRAY_TYPE undefined
#endif

#ifndef ARRAY_DOUBLET
# ifndef ARRAY_MARG
#  error ARRAY_MARG undefined
# endif
# ifndef ARRAY_MAX_MARG
#  error ARRAY_MAX_MARG undefined
# endif
# if ARRAY_MAX_MARG == 0 || ARRAY_MAX_MARG == 1
#  error ARRAY_MAX_MARG cannot be set to 0/1 for optimisation reason
# endif
# if ARRAY_MARG == 0
#  error ARRAY_MARG cannot be set to 0
# endif
#else
# define ARRAY_MARG 0
# define ARRAY_MAX_MARG 0
#endif

#ifndef ARRAY_PROTECT
# ifndef ARRAY_ERROR_VALUE
#  error ARRAY_PROTECT undefined, you must define it or ARRAY_ERROR_VALUE
# endif
#endif

#include <stdlib.h>
#include <string.h>
#include <stdbool.h>

#define ARRAY_GLUE_I(x, y) x##y
#define ARRAY_GLUE(x, y) ARRAY_GLUE_I(x, y)
#define ARRAY_NAMED(x) ARRAY_GLUE(x, ARRAY_POSTFIX)

#define ARRAY_STRUCT_NAME ARRAY_NAMED(t_array)

#ifdef ARRAY_LIB
typedef struct ARRAY_NAMED(s_array) {
	ARRAY_TYPE*	items;
	size_t		capacity;
	size_t		count;
}	ARRAY_STRUCT_NAME;

/**
 * @brief Internal function
 * 
 */

static inline ARRAY_TYPE
ARRAY_NAMED(array_oft)(void) {
	# ifdef ARRAY_PROTECT
		abort();
	# endif
	# ifdef ARRAY_ERROR_VALUE
		return (ARRAY_ERROR_VALUE);
	# endif
}

#ifdef ARRAY_DOUBLET
static bool
ARRAY_NAMED(array_add_double_mem)(ARRAY_STRUCT_NAME* array) {
	ARRAY_TYPE*		tmp;

	tmp = realloc(array->items,  sizeof(ARRAY_TYPE) * (array->capacity  * 2));
	if (!tmp)
		return (1);
	array->items = tmp;
	array->capacity *= 2;
	return (0);
}
#endif

#ifndef ARRAY_DOUBLET
static bool
ARRAY_NAMED(array_add_size_mem)(ARRAY_STRUCT_NAME* array, size_t size) {
	ARRAY_TYPE*		tmp;
	const size_t	added_unit = (((ARRAY_MARG - 1) + size) / ARRAY_MARG) * ARRAY_MARG;

	if (!size)
		return (0);

	tmp = realloc(array->items,  sizeof(ARRAY_TYPE) * (array->capacity + added_unit));
	if (!tmp)
		return (1);
	array->items = tmp;
	array->capacity += added_unit;
	return (0);
}
#endif

static inline bool
ARRAY_NAMED(array_add_mem)(ARRAY_STRUCT_NAME* array, size_t size) {
	(void)size;
	#ifdef ARRAY_DOUBLET
		return (ARRAY_NAMED(array_add_double_mem)(array));
	#else
		return (ARRAY_NAMED(array_add_size_mem)(array, ARRAY_MARG));
	#endif
}

static bool
ARRAY_NAMED(array_sub_mem)(ARRAY_STRUCT_NAME* array, size_t rm_size) {
	ARRAY_TYPE*	tmp;

	tmp = realloc(array->items, sizeof(ARRAY_TYPE) * (array->capacity - rm_size));
	if (!tmp)
		return (1);
	array->items = tmp;
	array->capacity -= rm_size;
	return (0);
}

static inline void
ARRAY_NAMED(array_check_sub_mem)(ARRAY_STRUCT_NAME* array) {
	const size_t free_space = array->capacity - array->count;
	if (free_space > ARRAY_MAX_MARG * ARRAY_MARG)
		ARRAY_NAMED(array_sub_mem)(array, free_space - ARRAY_MARG);
}

/**
 * @brief Implementation of Array
 * 
 */

ARRAY_STRUCT_NAME*
ARRAY_NAMED(array_init)(size_t len) {
	size_t const	alloc_size = len + ARRAY_MARG;

	if (!alloc_size)
		return (NULL);
	ARRAY_NAMED(t_array)* array = malloc(sizeof(ARRAY_STRUCT_NAME));
	if (!array)
		return (NULL);
	array->items = malloc(sizeof(ARRAY_TYPE) * alloc_size);
	if (!array->items) {
		free(array);
		return (NULL);
	}
	array->count = 0;
	array->capacity = alloc_size;
	return (array);
}

void
ARRAY_NAMED(array_destoy)(ARRAY_STRUCT_NAME* array) {
	free(array->items);
	free(array);
}

ARRAY_TYPE
ARRAY_NAMED(array_get)(ARRAY_STRUCT_NAME* array, size_t idx) {
	if (idx >= array->count)
		return (ARRAY_NAMED(array_oft)());
	return (array->items[idx]);
}

ARRAY_TYPE*
ARRAY_NAMED(array_get_ptr)(ARRAY_STRUCT_NAME* array, size_t idx) {
	if (idx >= array->count) {
		ARRAY_NAMED(array_oft)();
		return (NULL);
	}
	return (&(array->items[idx]));
}

bool
ARRAY_NAMED(array_set)(ARRAY_STRUCT_NAME* array, size_t idx, ARRAY_TYPE element) {
	if (idx >= array->count) {
		ARRAY_NAMED(array_oft)();
		return (1);
	}
	array->items[idx] = element;
	return (0);
}

bool
ARRAY_NAMED(array_push)(ARRAY_STRUCT_NAME* array, ARRAY_TYPE element) {
	if (array->count >= array->capacity) {
		if (ARRAY_NAMED(array_add_mem)(array, ARRAY_MARG))
			return (1);
		return (ARRAY_NAMED(array_push)(array, element)); // Tail recursion
	}
	array->items[array->count] = element;
	array->count++;
	return (0);
}

bool
ARRAY_NAMED(array_pop)(ARRAY_STRUCT_NAME* array) {
	if (!array->count) {
		ARRAY_NAMED(array_oft)();
		return (1);
	}
	array->count--;
	#ifndef ARRAY_DOUBLET
		ARRAY_NAMED(array_check_sub_mem)(array);
	#endif
	return (0);
}

size_t
ARRAY_NAMED(array_size)(ARRAY_STRUCT_NAME* array) {
	return (array->count);
}

size_t
ARRAY_NAMED(array_capacity)(ARRAY_STRUCT_NAME* array) {
	return (array->capacity);
}

bool
ARRAY_NAMED(array_fit)(ARRAY_STRUCT_NAME* array) {
	ARRAY_TYPE*	tmp;

	if (!array->count)
		return (1);
	tmp = realloc(array->items, sizeof(ARRAY_TYPE) * array->count);
	if (!tmp)
		return (1);
	array->items = tmp;
	array->capacity = array->count;
	return (0);
}

bool
ARRAY_NAMED(array_insert)(ARRAY_STRUCT_NAME* array, size_t idx, ARRAY_TYPE element) {
	if (idx > array->count) {
		ARRAY_NAMED(array_oft)();
		return (1);
	}
	if (array->count >= array->capacity) {
		if (ARRAY_NAMED(array_add_mem)(array, ARRAY_MARG))
			return (1);
	}
	memmove(&(array->items[idx + 1]), &(array->items[idx]), sizeof(ARRAY_TYPE) * (array->count - idx));
	array->items[idx] = element;
	array->count++;
	return (0);
}

bool
ARRAY_NAMED(array_insert_range)(ARRAY_STRUCT_NAME* array, size_t idx, const ARRAY_TYPE* elements, size_t nb_elements) {
	if (idx > array->count) {
		ARRAY_NAMED(array_oft)();
		return (1);
	}
	if (!nb_elements)
		return (0);
	if (array->count + nb_elements > array->capacity) {
		if (ARRAY_NAMED(array_add_mem)(array, nb_elements))
			return (1);
		return (ARRAY_NAMED(array_insert_range)(array, idx, elements, nb_elements)); // Tail recursion
	}
	memmove(&(array->items[idx + nb_elements]), &(array->items[idx]), sizeof(ARRAY_TYPE) * (array->count - idx));
	memcpy(&(array->items[idx]), elements, sizeof(ARRAY_TYPE) * (nb_elements));
	array->count += nb_elements;
	return (0);
}

bool
ARRAY_NAMED(array_erase)(ARRAY_STRUCT_NAME* array, size_t idx) {
	if (array->count <= idx) {
		ARRAY_NAMED(array_oft)();
		return (1);
	}
	memmove(&(array->items[idx]), &(array->items[idx + 1]), sizeof(ARRAY_TYPE) * (array->count - idx - 1));
	array->count--;
	#ifndef ARRAY_DOUBLET
		ARRAY_NAMED(array_check_sub_mem)(array);
	#endif
	return (0);
}

bool
ARRAY_NAMED(array_erase_range)(ARRAY_STRUCT_NAME* array, size_t idx_start, size_t idx_end) {
	size_t	len;
	if (idx_start > idx_end || array->count < idx_end) {
		ARRAY_NAMED(array_oft)();
		return (1);
	}
	else if (idx_start == idx_end)
		return (0);
	len = idx_end - idx_start;
	memmove(&(array->items[idx_start]), &(array->items[idx_start + len]), sizeof(ARRAY_TYPE) * (array->count - idx_start - len));
	array->count -=  len;
	#ifndef ARRAY_DOUBLET
		ARRAY_NAMED(array_check_sub_mem)(array);
	#endif
	return (0);
}

bool
ARRAY_NAMED(array_resize)(ARRAY_STRUCT_NAME* array, size_t len, bool fit) {
	ARRAY_TYPE*	tmp;
	const size_t size = (len + ARRAY_MARG * !fit);

	if (!size)
		return (1);
	tmp = realloc(array->items, sizeof(ARRAY_TYPE) * size);
	if (!tmp)
		return (1);
	array->items = tmp;
	array->capacity = size;
	array->count = (array->count >= len) ? len : array->count;
	return (0);
}

ARRAY_TYPE*
ARRAY_NAMED(array_clone_items)(const ARRAY_STRUCT_NAME* array) {
	ARRAY_TYPE*	res;

	res = malloc(sizeof(ARRAY_TYPE) * array->capacity);
	if (!res)
		return (NULL);
	memcpy(res, array->items, array->count * sizeof(ARRAY_TYPE));
	return (res);
}

ARRAY_STRUCT_NAME*
ARRAY_NAMED(array_clone)(const ARRAY_STRUCT_NAME* array) {
	ARRAY_STRUCT_NAME*	res;

	res = malloc(sizeof(ARRAY_STRUCT_NAME));
	if (!res)
		return (NULL);
	res->items = ARRAY_NAMED(array_clone_items)(array);
	if (!res->items) {
		free(res);
		return (NULL);
	}
	res->count = array->count;
	res->capacity = array->capacity;
	return (res);
}

/**
 * @brief Utils
 * 
 */

void
ARRAY_NAMED(bottomUpMerge)(ARRAY_TYPE* a, size_t left, size_t right, size_t end, ARRAY_TYPE* b, int (*cmp)(const ARRAY_TYPE*, const ARRAY_TYPE*)) {
	size_t i = left;
	size_t j = right;

	for (size_t k = left; k < end; ++k) {
		if (i < right && (j >= end || cmp(a + i, a + j))) {
			b[k] = a[i];
			i = i + 1;
		} else {
			b[k] = a[j];
			j = j + 1;
		}
	}
}

void
ARRAY_NAMED(bottomUpMergeSort)(ARRAY_TYPE* a, ARRAY_TYPE* b, size_t n, int (*cmp)(const ARRAY_TYPE*, const ARRAY_TYPE*)) {
	size_t		min_left;
	size_t		min_right;

	for (size_t width = 1; width < n; width *= 2) {
		for (size_t i = 0; i < n; i = i + 2 * width) {
			min_left = (i + width < n) ? i + width : n;
			min_right = (i + 2 * width < n) ? i + 2 * width : n;
			ARRAY_NAMED(bottomUpMerge)(a, i, min_left, min_right, b, cmp);
		}
		memcpy(a, b, n * sizeof(ARRAY_TYPE));
	}
}

void
ARRAY_NAMED(array_sort_preallocated)(ARRAY_STRUCT_NAME* array, ARRAY_STRUCT_NAME* buffer_array, int (*cmp)(const ARRAY_TYPE*, const ARRAY_TYPE*)) {
	ARRAY_NAMED(bottomUpMergeSort)(array->items, buffer_array->items, array->count, cmp);
}

bool
ARRAY_NAMED(array_sort)(ARRAY_STRUCT_NAME* array, int (*cmp)(const ARRAY_TYPE*, const ARRAY_TYPE*)) {
	ARRAY_TYPE* buffer = ARRAY_NAMED(array_clone_items)(array);
	if (!buffer)
		return (1);
	ARRAY_NAMED(bottomUpMergeSort)(array->items, buffer, array->count, cmp);
	free(buffer);
	return (0);
}

#endif

typedef struct ARRAY_NAMED(s_array) ARRAY_STRUCT_NAME;

/**
 * @brief	This function creates an ARRAY_STRUCT_NAME*; it allocates (len + ARRAY_MARG) * sizeof(ARRAY_STRUCT_NAME).
 *			ARRAY_MARG is added to the length to prevent reallocations.
 * 
 * @param len	Length of the array
 * @return		ARRAY_STRUCT_NAME* address of the array
 */
ARRAY_STRUCT_NAME*
ARRAY_NAMED(array_init)(size_t len);

/**
 * @brief	This function deletes an ARRAY_STRUCT_NAME* and its contents.
 * 
 * @param array	Array to delete
 */
void
ARRAY_NAMED(array_destoy)(ARRAY_STRUCT_NAME* array);

/**
 * @brief	This function gets a value from ARRAY_STRUCT_NAME*,
 *			it gets the element at idx, and if it is out of range, it calls array_oft.
 *			Its behavior can be changed with ARRAY_PROTECT and ARRAY_ERROR_VALUE.
 * 
 * @param array	Array to get
 * @param idx	Index of the element in the array
 * @return		ARRAY_TYPE element at array[idx]
 */
ARRAY_TYPE
ARRAY_NAMED(array_get)(ARRAY_STRUCT_NAME* array, size_t idx);

/**
 * @brief	This function gets a poiter to a value from ARRAY_STRUCT_NAME*,
 *			it gets the element at idx, and if it is out of range, it calls array_oft.
 *			Its behavior can be changed with ARRAY_PROTECT and ARRAY_ERROR_VALUE.
 * 
 * @param array	Array to get
 * @param idx	Index of the element in the array
 * @return		ARRAY_TYPE element at addr array[idx]
 */
ARRAY_TYPE*
ARRAY_NAMED(array_get_ptr)(ARRAY_STRUCT_NAME* array, size_t idx);

/**
 * @brief	This function sets a value in ARRAY_STRUCT_NAME*,
 *			it sets the element at idx, and if it is out of range, it calls array_oft.
 *			Its behavior can be changed with ARRAY_PROTECT and ARRAY_ERROR_VALUE.
 * 
 * @param idx		Index of the element in the array
 * @return true		On failure
 * @return false	On success
 */
bool
ARRAY_NAMED(array_set)(ARRAY_STRUCT_NAME* array, size_t idx, ARRAY_TYPE element);

/**
 * @brief	This function pushes an element to the end of ARRAY_STRUCT_NAME*,
 *			if the length of the array is not sufficient, it adds ARRAY_MARG.
 * 
 * @param array		Array to push to
 * @param element	Element to push
 * @return true		On failure
 * @return false	On success
 */
bool
ARRAY_NAMED(array_push)(ARRAY_STRUCT_NAME* array, ARRAY_TYPE element);

/**
 * @brief	This function removes an element from the end of ARRAY_STRUCT_NAME*,
 *			if the length of the array is too large, it subtracts ARRAY_MARG.
 * 
 * @param array		Array to pop from
 * @param element	Element to remove
 * @return true		On failure
 * @return false	On success
 */
bool
ARRAY_NAMED(array_pop)(ARRAY_STRUCT_NAME* array);

/**
 * @brief	This function returns how many elements are in the array.
 * 
 * @param array		Array to get the size of
 * @return size_t	Number of elements in the array
 */
size_t
ARRAY_NAMED(array_size)(ARRAY_STRUCT_NAME* array);

/**
 * @brief	This function returns the actual allocated memory length of the array.
 * 
 * @param array		Array to get the maximum size
 * @return size_t	Allocated memory length of the array
 */
size_t
ARRAY_NAMED(array_capacity)(ARRAY_STRUCT_NAME* array);

/**
 * @brief This function makes the allocated size of the array perfectly fit its contents.
 * 
 * @param array		Array to fit
 * @return size_t	Allocated memory length of the array
 */
bool
ARRAY_NAMED(array_fit)(ARRAY_STRUCT_NAME* array);

/**
 * @brief This function inserts an element at index idx.
 * 
 * @param array		Reference array
 * @param idx		Index to insert at
 * @param element	Element to insert
 * @return true		On failure
 * @return false	On success
 */
bool
ARRAY_NAMED(array_insert)(ARRAY_STRUCT_NAME* array, size_t idx, ARRAY_TYPE element);

/**
 * @brief This function inserts multiple elements at index idx.
 * 
 * @param array			Reference array
 * @param idx			Index to insert at
 * @param elements		Elements to insert
 * @param nb_elements	Number of elements in elements
 * @return true			On failure
 * @return false		On success
 */
bool
ARRAY_NAMED(array_insert_range)(ARRAY_STRUCT_NAME* array, size_t idx, const ARRAY_TYPE* elements, size_t nb_elements);

/**
 * @brief This function erases one element at index idx.
 * 
 * @param array			Reference array
 * @param idx			Index to erase
 * @return true			On failure
 * @return false		On success
 */
bool
ARRAY_NAMED(array_erase)(ARRAY_STRUCT_NAME* array, size_t idx);

/**
 * @brief This function erases multiple elements from idx_start to idx_end.
 * 
 * @param array			Reference array
 * @param idx_start		Start index of the range to erase
 * @param idx_end		End index of the range to erase
 * @return true			On failure
 * @return false		On success
 */
bool
ARRAY_NAMED(array_erase_range)(ARRAY_STRUCT_NAME* array, size_t idx_start, size_t idx_end);

/**
 * @brief This function resizes the array.
 * 
 * @param array			Reference array
 * @param len			Length of the array
 * @param fit			Makes the allocated memory fit the array
 * @return true			On failure
 * @return false		On success
 */
bool
ARRAY_NAMED(array_resize)(ARRAY_STRUCT_NAME* array, size_t len, bool fit);

/**
 * @brief This function clones the items of the array.
 *
 * @param array			Reference array
 * @return ARRAY_TYPE*	Pointer to the cloned items
 */
ARRAY_TYPE*
ARRAY_NAMED(array_clone_items)(const ARRAY_STRUCT_NAME* array);

/**
 * @brief This function clones the array.
 *
 * @param array					Reference array
 * @return ARRAY_STRUCT_NAME*	Pointer to the cloned array
 */
ARRAY_STRUCT_NAME*
ARRAY_NAMED(array_clone)(const ARRAY_STRUCT_NAME* array);

/**
 * @brief This function sorts the array using a preallocated buffer. This function cannot fail.
 *
 * @param array			Reference array to sort
 * @param buffer_array	Preallocated buffer array. It must have a capacity of at least array_count.
 * @param cmp			Comparison function used to sort the elements
 */
void
ARRAY_NAMED(array_sort_preallocated)(ARRAY_STRUCT_NAME* array, ARRAY_STRUCT_NAME* buffer_array, int (*cmp)(const ARRAY_TYPE*, const ARRAY_TYPE*));

/**
 * @brief This function sorts the array. It allocates a buffer and can therefore fail.
 *
 * @param array		Reference array to sort
 * @param cmp		Comparison function used to sort the elements
 * @return true		On success
 * @return false	On failure
 */
bool
ARRAY_NAMED(array_sort)(ARRAY_STRUCT_NAME* array, int (*cmp)(const ARRAY_TYPE*, const ARRAY_TYPE*));

#undef ARRAY_NAMED
#undef ARRAY_GLUE
#undef ARRAY_GLUE_I
#undef ARRAY_TYPE
#undef ARRAY_POSTFIX
#undef ARRAY_STRUCT_NAME
#undef ARRAY_MARG
#undef ARRAY_MAX_MARG
#undef ARRAY_PROTECT
#undef ARRAY_ERROR_VALUE
#undef ARRAY_DOUBLET