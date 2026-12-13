#define COMMANDS_INCLUDED

typedef struct command_block command_block;

#ifndef TYPES_INCLUDED
#include "types.h"
#endif

#ifndef EXPR_INCLUDED
#include "expr.h"
#endif

enum parse_context_option{
	PARSE_CONTEXT_CONSTRUCT,
	PARSE_CONTEXT_APPLY
};

typedef struct parse_context parse_context;

struct parse_context{
	enum parse_context_option option;
	dictionary *variables;
	dictionary *definitions;
	type *goal;
	parse_context *parent;
};

enum command_option{
	COMMAND_ASSIGN,
	COMMAND_DEFINE,
	COMMAND_GIVEN,
	COMMAND_CHOOSE
};

typedef struct command command;

struct command{
	enum command_option option;
	union{
		//COMMAND_ASSIGN
		struct{
			variable *target_variable;
			expr *source_expr;
		};
		//COMMAND_DEFINE
		struct{
			char *definition_name;
			type *definition_type;
			definition *target_definition;
		};
		//COMMAND_GIVEN
		struct{
			variable *given_var;
		};
		//COMMAND_CHOOSE
		struct{
			expr *choose_expr;
		};
	};
};

struct command_block{
	unsigned int num_commands;
	command *commands;
	//construct exprs create their own parse context, but apply exprs do not!
	parse_context *context;
};

