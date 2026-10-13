project (
	'array',
	'c',
	version : '0.1.0',
	# default_options : [
		# 'warning_level=3',
		# 'optimization=3',
		# 'c_std=c11',
		# 'werror=true',
		# 'debug=true',
	# ]
)

add_project_arguments(
	# '-pedantic-errors',
	language : 'c'
)

sources = files (
	'src/main.c',
)

includes = include_directories('include')
subdir('include')

executable(
	'array',
	sources
)
