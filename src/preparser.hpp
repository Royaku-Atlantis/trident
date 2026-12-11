#pragma once

#include "trident.hpp"

/*
 - clean_code_lines
	O Delete comments and big comments
	X spaces everywere it needs to
	O Trim - Delete comment
	
 - Func separation
	X move functions out into "call_ret" commands
	
 - Variable affectation setup
	X varname <op(2)>= <args> -> set varname varname + ( <args> )
	
 - Loops setup
	X if unless else to jump
	X loops{ continue/break } to to jumps

 X = not done
 ~ = in the work
 O = done
*/

//trim and adds space where needed
void preparser_command_add_spaces(String & comment);

//find a substring in a string, while not taking into account "text in quotes like this"
int find_nonstring_substr_in_command(const String & comment, const String & substr, int start = 0);

//delete small comments and big comments
#define COM_STR "#"
#define BIGCOM_STR "###"
void remove_comments(CodeLines & func_code);

void code_set_affectation(CodeLines & func_code);