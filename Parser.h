#pragma once
#include <string>
#include <iostream>
#include <unordered_set>
#include <unordered_map>

#include "Lexer.h"

void raise_parse_error(const std::string& err) {
	std::cout << "PARSE ERROR : " << err << '\n';
	exit(-1);
}



std::unordered_set<token_type> valid_types = { token_type::VOID, 
											   token_type::CHAR,
											   token_type::DOUBLE,
											   token_type::FLOAT,
											   token_type::INT,
											   token_type::LONG,
											   token_type::SHORT,
											   token_type::BOOL};

enum class type_t {
	VOID,
	CHAR,
	DOUBLE,
	FLOAT,
	INT,
	LONG,
	SHORT,
	BOOL,

	VOID_PTR,
	CHAR_PTR,
	DOUBLE_PTR,
	FLOAT_PTR,
	INT_PTR,
	LONG_PTR,
	SHORT_PTR,
	BOOL_PTR,

	CHAR_ARRAY,
	DOUBLE_ARRAY,
	FLOAT_ARRAY,
	INT_ARRAY,
	LONG_ARRAY,
	SHORT_ARRAY,
	BOOL_ARRAY
};

enum class type_modifier {
	SIGNED,
	UNSIGNED
};

struct var_type {
	type_t type = type_t::VOID;
	type_modifier mod = type_modifier::SIGNED;
};

std::string type_to_str(var_type t) {
	const char* types_str[23] = { "void","char","double","float","int","long","short","bool",
							      "void*","char*","double*","float*","int*","long*","short*","bool*",
							     "char[]","double[]","float[]","int[]","long[]","short[]","bool[]" };
	return std::string(types_str[(size_t)t.type]);
}

enum class node_t {
	UNKNOWN,
	ROOT,

	STMT_FUNC_DEC,
	STMT_FUNC_DEF,
	STMT_VAR_DEC,
	STMT_VAR_DEF,
	STMT_VAR_ASSIGN,
	STMT_VAR_AUG_ASSIGN,
	STMT_RETURN,
	STMT_IF,
	STMT_FOR,
	STMT_WHILE,
	STMT_DO,
	STMT_BREAK,
	STMT_CONTINUE,
	STMT_CODEBLOCK,

	OP_PLUS,
	OP_MINUS,
	OP_MUL,
	OP_DIVIDE,
	OP_MOD,
	OP_PLUS_PLUS,
	OP_MINUS_MINUS,

	EXPR_BINARY_OP,
	EXPR_UNARY_OP,
	EXPR_FUNC_CALL,
	EXPR_IDNEXING,
	EXPR_MEMBER_SELECT,

	LITERAL_STR,
	LITERAL_DBL,
	LITERAL_FLT,
	LITERAL_INT,
	LITERAL_BOOL,

	VAR,
};

struct node {
	node_t node_type = node_t::UNKNOWN;
	std::vector<node> child_nodes;

	//extra node members depending on node type
	var_type literal_type;

	union
	{
		long      long_value = 0;
		char      char_value;
		double  double_value;
		float    float_value;
		int        int_value;	
		uint32_t   uint_value;
		short    short_value;
		bool      bool_value;
	};
	std::string    str_value;

};


node token_to_literal_node(token token) {
	node node;
	switch (token.type)
	{
	case token_type::LITERAL_STR: {
		node.node_type = node_t::LITERAL_STR;
		node.str_value = token.value;
		break;
	}
	case token_type::LITERAL_DBL: {
		node.node_type = node_t::LITERAL_DBL;
		try_parse_dbl(token.value, &node.double_value);
		break;
	}
	case token_type::LITERAL_FLT: {
		node.node_type = node_t::LITERAL_FLT;
		try_parse_flt(token.value, &node.float_value);
		break;
	}
	case token_type::LITERAL_INT: {
		node.node_type = node_t::LITERAL_INT;
		if (try_parse_int(token.value, &node.int_value)) break;
		if (try_parse_hex(token.value, &node.uint_value)) break;
		if (try_parse_bin(token.value, &node.uint_value)) break;
		raise_token_error("Invalid numeric -> " + token.value);
		break;
	}
	case token_type::LITERAL_BOOL: {
		node.node_type = node_t::LITERAL_BOOL;
		try_parse_bool(token.value, &node.bool_value);
		break;
	}
	default:
		break;
	}

	return node;
}

std::string node_to_str(const node& n) {
	switch (n.node_type)
	{
	case node_t::UNKNOWN: {
		return "Unknown()";
	}
	case node_t::ROOT: {
		std::string s;
		for (const node& n : n.child_nodes) {
			s += node_to_str(n) + '\n';
		}
		return s;
	}		
	case node_t::STMT_FUNC_DEC: {
		std::string s;
		s += "FunctionDecalration(return_type = " + type_to_str(n.literal_type) + ", name = " + n.str_value + ", params = [";
		size_t i = 0;
		while (n.child_nodes[i].node_type == node_t::VAR) {
			s += node_to_str(n.child_nodes[i]) + ",";
			i++;
		}
		s += "])";
		return s;
	}
	case node_t::STMT_FUNC_DEF: {
		std::string s;
		s += "FunctionDefinition(return_type = " + type_to_str(n.literal_type) + ", name = " + n.str_value + ", params = [";
		size_t i = 0;
		while (n.child_nodes[i].node_type == node_t::VAR) {
			s += node_to_str(n.child_nodes[i]) + ",";
			i++;
		}
		s += "], body = " + node_to_str(n.child_nodes[i]) + ")";
		return s;
	}
	case node_t::STMT_VAR_DEC:
		break;
	case node_t::STMT_VAR_DEF:
		break;
	case node_t::STMT_VAR_ASSIGN:
		break;
	case node_t::STMT_VAR_AUG_ASSIGN:
		break;
	case node_t::STMT_RETURN: {
		return "Return(expression=" + node_to_str(n.child_nodes[0]) + ")";
	}
	case node_t::STMT_IF:
		break;
	case node_t::STMT_FOR:
		break;
	case node_t::STMT_WHILE:
		break;
	case node_t::STMT_DO:
		break;
	case node_t::STMT_BREAK: {
		return "Break()";
	}
	case node_t::STMT_CONTINUE: {
		return "Continue()";
	}
	case node_t::STMT_CODEBLOCK: {
		std::string s = "CodeBlock(statements = [";
		for (const node& stmt : n.child_nodes) {
			s += node_to_str(stmt) + ", ";
		}
		return s + "])";
	}
	case node_t::OP_PLUS:
		break;
	case node_t::OP_MINUS:
		break;
	case node_t::OP_MUL:
		break;
	case node_t::OP_DIVIDE:
		break;
	case node_t::OP_MOD:
		break;
	case node_t::OP_PLUS_PLUS:
		break;
	case node_t::OP_MINUS_MINUS:
		break;
	case node_t::EXPR_BINARY_OP:
		break;
	case node_t::EXPR_UNARY_OP:
		break;
	case node_t::EXPR_FUNC_CALL:
		break;
	case node_t::EXPR_IDNEXING:
		break;
	case node_t::EXPR_MEMBER_SELECT:
		break;
	case node_t::LITERAL_STR: {
		return "LiteralString(" + n.str_value + ")";
	}
	case node_t::LITERAL_DBL: {
		return "LiteralDouble(" + std::to_string(n.double_value) + ")";
	}
	case node_t::LITERAL_FLT: {
		return "LiteralFloat(" + std::to_string(n.float_value) + ")";
	}
	case node_t::LITERAL_INT: {
		return "LiteralInteger(" + std::to_string(n.int_value) + ")";
	}
	case node_t::LITERAL_BOOL: {
		return "LiteralBoolean(" + std::to_string(n.bool_value) + ")";
	}
	case node_t::VAR: {
		if (n.str_value.empty()) {
			return "Variable(value = " + node_to_str(n.child_nodes[0]) + ")";
		}
		return "Variable(name = " + n.str_value + ", value = " + node_to_str(n.child_nodes[0]) + ")";
	}
	default:
		return "NodeError()";
	}

	return "";
}


bool try_parse_type(const std::vector<token>& tokens, size_t* start_index, var_type* var_type) {
	
	enum class state {
		CHECK_SIGNED_UNSIGNED,
		CHECK_TYPE,
		CHECK_IS_PTR,
		DONE
	};
	state state = state::CHECK_SIGNED_UNSIGNED;

	size_t index = *start_index;
	while (index < tokens.size() && state != state::DONE) {
		token next = tokens[index];
		switch (state)
		{
		case state::CHECK_SIGNED_UNSIGNED:
			if (next.type == token_type::SIGNED) {
				var_type->mod = type_modifier::SIGNED;
				index++;
			}
			else if (next.type == token_type::UNSIGNED) {
				var_type->mod = type_modifier::UNSIGNED;
				index++;
			}
			state = state::CHECK_TYPE;
			break;
		case state::CHECK_TYPE:
			if (valid_types.contains(next.type)) {
				var_type->type = (type_t)(next.type);
			}
			else {
				return false;
			}
			state = state::CHECK_IS_PTR;
			index++;
			break;
		case state::CHECK_IS_PTR:
			if (next.type == token_type::STAR) {
				var_type->type = (type_t)((uint32_t)var_type->type + 8);
				index++;
			}
			state = state::DONE;
			break;
		default:
			break;
		}
	}

	*start_index = index;
	return true;
}

bool try_parse_expr_binary_op(const std::vector<token>& tokens, size_t* start_index, node* bbinary_op) {
	return false;
}

bool try_parse_expr_unary_op(const std::vector<token>& tokens, size_t* start_index, node* unary_op) {
	return false;
}

bool try_parse_expr_func_call(const std::vector<token>& tokens, size_t* start_index, node* func_call) {
	return false;
}

bool try_parse_expr_indexing(const std::vector<token>& tokens, size_t* start_index, node* indexing) {
	return false;
}

bool try_parse_expr_member_select(const std::vector<token>& tokens, size_t* start_index, node* member_select) {
	return false;
}

bool try_parse_expr(const std::vector<token>& tokens, node* expr) {
	//Convert the tokens into a tree of expression nodes
	// (1 + 2) * 3
	//                 +----------------+
	//                 |expr (binary_op)|
	//                 +----------------+
	//                   /        \
	//      +----------------+     3
	//      |expr (binary_op)|
	//      +----------------+
	//           /    \
	//          1       2

	//Tree is built as a priority queue (heap) with operator precedence

	//single token evaluations (literals)
	if (tokens.size() == 1) {
		token literal_token = tokens[0];
		if ((int)literal_token.type >= 57 && (int)literal_token.type <= 61) {
			*expr = token_to_literal_node(literal_token);
			return true;
		}
	}

	//multi token evaluation
	
	__debugbreak();
	return false;
}


bool try_parse_stmt_return(const std::vector<token>& tokens, size_t* start_index, node* return_stmt) {
	// return <expression> ;

	enum class state {
		CHECK_RETURN,
		CHECK_EXPRESSION,
		DONE
	};

	state state = state::CHECK_RETURN;

	std::vector<token> return_expr_tokens;

	size_t index = *start_index;
	while (index < tokens.size() && state != state::DONE) {
		token next = tokens[index];
		switch (state)
		{
		case state::CHECK_RETURN: {
			if (next.type == token_type::RETURN) {
				state = state::CHECK_EXPRESSION;
				index++;
			}
			else {
				return false;
			}
			break;
		}		
		case state::CHECK_EXPRESSION: {
			if (next.type == token_type::SEMICOLON) {
				//save expression
				node return_expr;
				if (try_parse_expr(return_expr_tokens, &return_expr)) {
					return_stmt->child_nodes.push_back(return_expr);
					state = state::DONE;
					index++;
				}
			}
			else {
				return_expr_tokens.push_back(next);
				index++;
				state = state::CHECK_EXPRESSION;
			}
			break;
		}		
		case state::DONE:
			break;
		default:
			break;
		}
	}

	if (state != state::DONE)
		return false;

	*start_index = index;
	return_stmt->node_type = node_t::STMT_RETURN;

	return true;
}

bool try_parse_stmt_var_dec(const std::vector<token>& tokens, size_t* start_index, node* var_dec) {
	// <type> <variable name> ;

	enum class state {
		CHECK_TYPE,
		CHECK_NAME,
		CHECK_SEMI_COLON,
		DONE
	};

	state state = state::CHECK_TYPE;

	size_t index = *start_index;
	while (index < tokens.size() && state != state::DONE) {
		token next = tokens[index];
		switch (state)
		{
		case state::CHECK_TYPE:
			if (!try_parse_type(tokens, &index, &var_dec->literal_type)) {
				return false;
			}
			state = state::CHECK_NAME;
			break;
		case state::CHECK_NAME:
			if (next.type != token_type::IDENTIFIER) {
				return false;
			}
			var_dec->str_value = next.value;
			state = state::CHECK_SEMI_COLON;
			index++;
			break;
		case state::CHECK_SEMI_COLON:
			if (next.type == token_type::SEMICOLON) {
				index++;
				state = state::DONE;
			}
			else {
				return false;
			}
			break;
		case state::DONE:
			break;
		default:
			break;
		}
	}
	*start_index = index;

	var_dec->node_type = node_t::STMT_VAR_DEC;
	return true;
}

bool try_parse_stmt_var_def(const std::vector<token>& tokens, size_t* start_index, node* var_def) {
	//<type> <variable name> = <expression> ;

	enum class state {
		CHECK_TYPE,
		CHECK_NAME,
		CHECK_EQUALS,
		CHECK_EXPRESSION,
		DONE
	};

	state state = state::CHECK_TYPE;

	std::vector<token> assign_expr_tokens;

	size_t index = *start_index;
	while (index < tokens.size() && state != state::DONE) {
		token next = tokens[index];
		switch (state)
		{
		case state::CHECK_TYPE:
			if (!try_parse_type(tokens, &index, &var_def->literal_type)) {
				return false;
			}
			state = state::CHECK_NAME;
			break;
		case state::CHECK_NAME:
			if (next.type != token_type::IDENTIFIER) {
				return false;
			}
			var_def->str_value = next.value;
			state = state::CHECK_EQUALS;
			index++;
			break;
		case state::CHECK_EQUALS:
			if (next.type == token_type::ASSIGN) {
				state = state::CHECK_EXPRESSION;
				index++;
			}
			else {
				return false;
			}
			break;
		case state::CHECK_EXPRESSION: {
			if (next.type == token_type::SEMICOLON) {
				//save expression
				node assign_expr;
				if (try_parse_expr(assign_expr_tokens, &assign_expr)) {
					var_def->child_nodes.push_back(assign_expr);
					state = state::DONE;
					index++;
				}
			}
			else {
				assign_expr_tokens.push_back(next);
				index++;
				state = state::CHECK_EXPRESSION;
			}
			break;
		}	
		case state::DONE:
			break;
		default:
			break;
		}
	}
	*start_index = index;

	var_def->node_type = node_t::STMT_VAR_DEF;
	return true;
}

bool try_parse_stmt_var_assign(const std::vector<token>& tokens, size_t* start_index, node* var_assign) {
	return false;
}

bool try_parse_stmt_var_aug_assign(const std::vector<token>& tokens, size_t* start_index, node* var_aug_assign) {
	return false;
}


bool try_parse_stmt_codeblock(const std::vector<token>& tokens, size_t* start_index, node* codeblock) {
	// { <statement>;    <statement>; }
	
	enum class state {
		CHECK_OPEN_BRACE,
		CHECK_STMT,
		CHECK_CLOSE_BRACE,
		DONE
	};

	state state = state::CHECK_OPEN_BRACE;

	size_t index = *start_index;
	while (index < tokens.size() && state != state::DONE) {
		token next = tokens[index];
		switch (state)
		{
		case state::CHECK_OPEN_BRACE:
		{
			if (next.type == token_type::OPEN_BRACE) {
				state = state::CHECK_STMT;
				index++;
			}
			break;
		}		
		case state::CHECK_STMT:
		{
			//Check to see what the next statement could be otherwise check for end of code block
			node stmt;
			if (try_parse_stmt_return(tokens, &index, &stmt)) {
				codeblock->child_nodes.push_back(stmt);
			}
			else {
				state = state::CHECK_CLOSE_BRACE;
			}
			break;
		}		
		case state::CHECK_CLOSE_BRACE:
		{
			if (next.type == token_type::CLOSE_BRACE) {
				state = state::DONE;
				index++;
			}
			break;
		}		
		case state::DONE:
			break;
		default:
			break;
		}
	}
	*start_index = index;

	codeblock->node_type = node_t::STMT_CODEBLOCK;
	return true;
}

bool try_parse_stmt_func_dec(const std::vector<token>& tokens, size_t* start_index, node* func_dec) {
	// <return type> <function name> ( <arg type> <arg name>, ... );
	
	enum class state {
		CHECK_RETURN_TYPE,
		CHECK_FUNCTION_NAME,
		CHECK_OPEN_PARAN,
		CHECK_VAR_NAME,
		CHECK_VAR_TYPE,
		CHECK_COMMA,
		CHECK_CLOSE_PARAN,
		CHECK_SEMI_COLON,
		DONE
	};
	
	state state = state::CHECK_RETURN_TYPE;

	size_t index = *start_index;
	while (index < tokens.size() && state != state::DONE) {
		token next = tokens[index];
		switch (state)
		{
		case state::CHECK_RETURN_TYPE:
			if (!try_parse_type(tokens, &index, &func_dec->literal_type)) {
				return false;
			}
			state = state::CHECK_FUNCTION_NAME;
			break;
		case state::CHECK_FUNCTION_NAME:
			if (next.type != token_type::IDENTIFIER) {
				return false;
			}
			func_dec->str_value = next.value;
			index++;
			state = state::CHECK_OPEN_PARAN;
			break;
		case state::CHECK_OPEN_PARAN:
			if (next.type == token_type::OPEN_PAREN) {
				index++;
				state = state::CHECK_VAR_TYPE;	
			}
			else {
				return false;
			}
			break;
		case state::CHECK_VAR_NAME:
			if (next.type != token_type::IDENTIFIER) {
				return false;
			}
			func_dec->child_nodes.back().str_value = next.value;
			index++;
			state = state::CHECK_COMMA;
			break;
		case state::CHECK_VAR_TYPE:
			func_dec->child_nodes.push_back(node());
			func_dec->child_nodes.back().node_type = node_t::VAR;
			if (!try_parse_type(tokens, &index, &func_dec->child_nodes.back().literal_type)) {
				return false;
			}
			state = state::CHECK_VAR_NAME;
			break;
		case state::CHECK_COMMA:
			if (next.type == token_type::COMMA) {
				state = state::CHECK_VAR_TYPE;
				index++;
			}
			else {
				state = state::CHECK_CLOSE_PARAN;
			}	
			break;
		case state::CHECK_CLOSE_PARAN:
			if (next.type == token_type::CLOSE_PAREN) {
				state = state::CHECK_SEMI_COLON;
				index++;
			}
			else {
				return false;
			}
			break;
		case state::CHECK_SEMI_COLON:
			if (next.type == token_type::SEMICOLON) {
				state = state::DONE;
				index++;
			}
			else {
				return false;
			}
			break;
		case state::DONE:
			break;
		default:
			break;
		}
	}
	*start_index = index;

	func_dec->node_type = node_t::STMT_FUNC_DEC;
	return true;
}

bool try_parse_stmt_func_def(const std::vector<token>& tokens, size_t* start_index, node* func_def) {
	//<return type> <function name> (<param type> <param name>,...){ <codeblock> }

	enum class state {
		CHECK_RETURN_TYPE,
		CHECK_FUNCTION_NAME,
		CHECK_OPEN_PARAN,
		CHECK_VAR_NAME,
		CHECK_VAR_TYPE,
		CHECK_COMMA,
		CHECK_CLOSE_PARAN,
		CHECK_CODEBLOCK,
		DONE
	};

	state state = state::CHECK_RETURN_TYPE;

	size_t index = *start_index;
	while (index < tokens.size() && state != state::DONE) {
		token next = tokens[index];
		switch (state)
		{
		case state::CHECK_RETURN_TYPE:
			if (!try_parse_type(tokens, &index, &func_def->literal_type)) {
				return false;
			}
			state = state::CHECK_FUNCTION_NAME;
			break;
		case state::CHECK_FUNCTION_NAME:
			if (next.type != token_type::IDENTIFIER) {
				return false;
			}
			func_def->str_value = next.value;
			index++;
			state = state::CHECK_OPEN_PARAN;
			break;
		case state::CHECK_OPEN_PARAN:
			if (next.type == token_type::OPEN_PAREN) {
				index++;
				state = state::CHECK_VAR_TYPE;
			}
			else {
				return false;
			}
			break;
		case state::CHECK_VAR_NAME:
			if (next.type != token_type::IDENTIFIER) {
				return false;
			}
			func_def->child_nodes.back().str_value = next.value;
			index++;
			state = state::CHECK_COMMA;
			break;
		case state::CHECK_VAR_TYPE:
			func_def->child_nodes.push_back(node());
			func_def->child_nodes.back().node_type = node_t::VAR;
			if (!try_parse_type(tokens, &index, &func_def->child_nodes.back().literal_type)) {
				return false;
			}
			state = state::CHECK_VAR_NAME;
			break;
		case state::CHECK_COMMA:
			if (next.type == token_type::COMMA) {
				state = state::CHECK_VAR_TYPE;
				index++;
			}
			else {
				state = state::CHECK_CLOSE_PARAN;
			}
			break;
		case state::CHECK_CLOSE_PARAN:
			if (next.type == token_type::CLOSE_PAREN) {
				state = state::CHECK_CODEBLOCK;
				index++;
			}
			else {
				return false;
			}
			break;
		case state::CHECK_CODEBLOCK:
		{
			if (next.type == token_type::OPEN_BRACE) {
				node codeblock;
				if (try_parse_stmt_codeblock(tokens, &index, &codeblock)) {
					func_def->child_nodes.push_back(codeblock);
					state = state::DONE;
					index++;
				}
				else {
					return false;
				}
			}
			else {
				raise_parse_error("Expected a function body");
			}
			break;
		}	
		case state::DONE:
			break;
		default:
			break;
		}
	}
	*start_index = index;

	func_def->node_type = node_t::STMT_FUNC_DEF;
	return false;
}


node parse(const std::vector<token>& tokens) {
	node root;
	size_t index = 0;

	while (index < tokens.size() && tokens[index].type != token_type::END_OF_FILE) {
		node node;
		if (try_parse_stmt_func_def(tokens, &index, &node)) {
			root.child_nodes.push_back(node);
		}
		else if (try_parse_stmt_func_dec(tokens, &index, &node)) {
			root.child_nodes.push_back(node);
		}
		else if (try_parse_stmt_var_def(tokens, &index, &node)) {
			root.child_nodes.push_back(node);
		}
		else if (try_parse_stmt_var_dec(tokens, &index, &node)) {
			root.child_nodes.push_back(node);
		}
		else {
			raise_parse_error("Invalid statement -> " + tokens[index].value);
		}
	} 

	root.node_type = node_t::ROOT;
	return root;
}