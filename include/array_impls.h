#ifndef ARRAY_IMPLS_H
# define ARRAY_IMPLS_H

# include <stdint.h>

# define ARRAY_PROTECT			// If this is define if an error occure sigkill are call
# define ARRAY_ERRROR_VALUE	100	// Value that return if an error occure (out of range....)
# define ARRAY_MARG 10			// Additional memory added at initialization
# define ARRAY_MAX_MARG 2		// How many ARRAY_MARG of additional memory before free it
# define ARRAY_POSTFIX _i32
# define ARRAY_TYPE int32_t
# include "array_generic.h"

typedef struct s_vec {
	int	x;
	int	y;
}	t_vec;

# define ARRAY_PROTECT			// If this is define if an error occure sigkill are call
# define ARRAY_ERRROR_VALUE	(t_vec){.x=0, .y=0}	// Value that return if an error occure (out of range....)
# define ARRAY_MARG 10			// Additional memory added at initialization
# define ARRAY_MAX_MARG 2		// How many ARRAY_MARG of additional memory before free it
# define ARRAY_POSTFIX _vec
# define ARRAY_TYPE t_vec
# include "array_generic.h"

#endif