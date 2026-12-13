#define TYPES_INCLUDED

enum type_option{
	PRODUCT,
	SUM,
	OR,
	DEFINITION,
	TYPE_VAR_DEPEND,
};

enum definition_option{
	DEFINITION_USER_DEFINED,
	DEFINITION_PRIMITIVE,
	DEFINITION_BOUND
};

enum variable_option{
	VARIABLE_USER_DEFINED,
	VARIABLE_PRIMITIVE,
	VARIABLE_BOUND
};

enum argument_option{
	ARGUMENT_DOT_PRODUCT,
	ARGUMENT_DOT_SUM,
	ARGUMENT_BOUND,
	ARGUMENT_ENVIRONMENT,
	ARGUMENT_CONSTANT
};

enum coercion_map_option{
	COERCION_MAP_NONE,
	COERCION_MAP_ENVIRONMENT,
	COERCION_MAP_BOUND
};

typedef struct type type;

typedef struct definition definition;

typedef struct variable variable;

typedef struct argument argument;

typedef struct coercion_map coercion_map;

struct coercion_map{
	enum coercion_map_option option;

	union{
		//COERCION_MAP_ENVIRONMENT
		variable *coercion_variable;
		//COERCION_MAP_BOUND
		type *subtype;
	};

	int bound_min;
	int bound_max;
};

struct type{
	enum type_option option;
	int num_bound_vars;

	union{
		//PRODUCT, SUM
		struct{
			char *input_name;
			type *input_type;
			type *output_type;
			//Reserved for type duplication
			type *duplication_target;
		};

		//OR
		struct{
			type *type0;
			type *type1;
		};

		//DEFINITION
		struct{
			definition *definition_data;
			argument **arguments;
		};
	};

	type *parent;

	//Reserved for type coercion
	coercion_map source;
};

struct argument{
	enum argument_option option;

	union{
		//ARGUMENT_DOT_PRODUCT
		//ARGUMENT_DOT_SUM
		struct{
			argument *argument0;
			union{
				argument *argument1;
				char *element_name;
			};
		};
		//ARGUMENT_BOUND
		type *subtype_source;
		//ARGUMENT_ENVIRONMENT
		variable *argument_variable;
		//ARGUMENT_CONSTANT
		//TODO
		
	};
};

struct variable{
	enum variable_option option;

	char *name;
	union{
		type *subtype_source;
		type *variable_type;
	};
};

struct definition{
	enum definition_option option;
	char *name;

	unsigned int num_arguments;
	type *definition_type;
};

void skip_whitespace(char **c);
int is_alpha(char c);
int is_numeric(char c);
int is_identifier_char(char c);
int get_identifier_name_length(char *c);
type *parse_type(char **c, unsigned int num_bound_vars);
void print_type(type *input_type);
void free_type(type *input);

