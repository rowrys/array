# ifndef ARRAY_POSTFIX
#  error ARRAY_POSTFIX undefined
# endif
# ifndef ARRAY_TYPE
#  error ARRAY_TYPE undefined
# endif
# ifndef ARRAY_MARG
#  error ARRAY_MARG undefined
# endif
# ifndef ARRAY_MAX_MARG
#  error ARRAY_MAX_MARG undefined
# endif
# ifndef ARRAY_PROTECT
#  ifndef ARRAY_ERRROR_VALUE
#   error ARRAY_PROTECT undefined, you must define it or ARRAY_ERRROR_VALUE
#  endif
# endif

# include <stdlib.h>
# include <stdbool.h>
# include <signal.h>

# define ARRAY_GLUE_I(x, y) x##y
# define ARRAY_GLUE(x, y) ARRAY_GLUE_I(x, y)
# define ARRAY_NAMED(x) ARRAY_GLUE(x, ARRAY_POSTFIX)

# define ARRAY_STRUCT_NAME ARRAY_NAMED(t_array)

typedef struct ARRAY_NAMED(s_array) {
	ARRAY_TYPE*	items;
	size_t		base_len;
	size_t		capacity;
	size_t		count;
}	ARRAY_STRUCT_NAME;

// Internal function

static inline ARRAY_TYPE
ARRAY_NAMED(array_oft)(void) {
	# ifdef ARRAY_PROTECT
		kill(0, SIGKILL);
	# endif
	# ifdef ARRAY_ERRROR_VALUE
		return (ARRAY_ERRROR_VALUE);
	# endif
	return (0);			// This line of code should never be pass
}

bool
ARRAY_NAMED(array_add_mem)(ARRAY_STRUCT_NAME* array) {
	ARRAY_TYPE*	tmp;

	tmp = realloc(array->items,  sizeof(ARRAY_TYPE) * (array->capacity + ARRAY_MARG));
	if (!tmp)
		return (1);
	array->items = tmp;
	array->capacity += ARRAY_MARG;
	array->base_len += ARRAY_MARG;
	return (0);
}

bool
ARRAY_NAMED(array_sub_mem)(ARRAY_STRUCT_NAME* array) {
	ARRAY_TYPE*	tmp;

	tmp = realloc(array->items,  sizeof(ARRAY_TYPE) * (array->capacity - ARRAY_MARG));
	if (!tmp)
		return (1);
	array->items = tmp;
	array->capacity -= ARRAY_MARG;
	array->base_len -= ARRAY_MARG;
	return (0);
}

// Implementation of Array

ARRAY_STRUCT_NAME*
ARRAY_NAMED(array_init)(size_t len) {
	ARRAY_NAMED(t_array)* array = malloc(sizeof(ARRAY_STRUCT_NAME));
	if (!array)
		return (NULL);
	array->items = malloc(sizeof(ARRAY_TYPE) * (len + ARRAY_MARG));
	if (!array->items) {
		free(array);
		return (NULL);
	}
	array->count = 0;
	array->base_len = len;
	array->capacity = len + ARRAY_MARG;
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

bool
ARRAY_NAMED(array_set)(ARRAY_STRUCT_NAME* array, size_t idx, ARRAY_TYPE element) {
	if (idx >= array->count)
		return (ARRAY_NAMED(array_oft)());
	array->items[idx] = element;
	return (0);
}

bool
ARRAY_NAMED(array_push)(ARRAY_STRUCT_NAME* array, ARRAY_TYPE element) {
	if (array->count >= array->capacity) {
		if (ARRAY_NAMED(array_add_mem)(array))
			return (1);
		return (ARRAY_NAMED(array_push)(array, element)); // Tail recursion
	}
	array->items[array->count] = element;
	array->count++;
	return (0);
}

bool
ARRAY_NAMED(array_pop)(ARRAY_STRUCT_NAME* array) {
	if (!array->count)
		return (ARRAY_NAMED(array_oft)());
	array->count--;
	if (array->capacity - array->base_len > ARRAY_MAX_MARG * ARRAY_MARG)
		ARRAY_NAMED(array_sub_mem)(array);
	return (0);
}

#undef ARRAY_NAMED
#undef ARRAY_GLUE
#undef ARRAY_GLUE_I
#undef ARRAY_TYPE
#undef ARRAY_POSTFIX
#undef ARRAY_STRUCT_NAME
#undef ARRAY_MARG
#undef ARRAY_MAX_MARG
#undef ARRAY_PROTECT
#undef ARRAY_ERRROR_VALUE