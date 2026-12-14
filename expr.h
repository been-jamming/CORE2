#define EXPR_INCLUDED

#ifndef TYPES_INCLUDED
#include "types.h"
#endif

#ifndef COMMANDS_INCLUDED
#include "commands.h"
#endif

enum expr_option{
	EXPR_APPLY,
	EXPR_CONSTRUCT,
	EXPR_VARIABLE,
	EXPR_EXPAND,
	EXPR_CONTRACT
};

typedef struct expr expr;
typedef struct expr_operation expr_operation;
typedef struct expr_primitive_func expr_primitive_func;
typedef struct expr_constant expr_constant;

struct expr{
	enum expr_option option;
	char *text_origin;
	expr *parent;

	union{
		//EXPR_APPLY
		//EXPR_CONSTRUCT
		struct{
			union{
				//EXPR_APPLY
				struct{
					expr *applying_expr;
				};
				//EXPR_CONSTRUCT
				struct{
					type *constructing_type;
				};
			};
			command_block *commands;
		};
		//EXPR_VARIABLE
		variable *expr_var;
		//EXPR_EXPAND
		//EXPR_CONTRACT
		expr *next_expr;
	};
};

expr *parse_expr(char **c);

