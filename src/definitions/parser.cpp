#include "../parser.hpp"

// for example, transform the text "print "caca" 3 *" into
// command : TYPE=CMD_PRINT - string "caca" - number 3 - operator OPn_MUL

// .ATL TO .TRD
//infix to postfix etc...


/* ----------------------- */
/* .TRD TO PURE TRIDENT	*/
/* ----------------------- */

// TODO : backslash support
Index get_word(const String & input_string, Index starthere, String & word)
{
	word = "";//empty the value before we modify it

	//if the index is already too far, then its finished
	if (input_string.size()<=(starthere))
		return starthere;

	//remove the space if it start with spaces
	while (std::isspace(input_string[starthere])
		or input_string[starthere] == ',') //to make more lisible .atl code
		starthere ++;
	
	//remove end comment
	if (input_string[starthere]=='#')
	{
		word = "";
		return input_string.length();
	}

	//std::cout << "start at " << starthere << "in str '" << input_string << "' -> " ; //debug

	char endcase = ' ';
	//if the first char of the word is a " -> do until char is '"'
	bool there_just_was_an_antislash = false;
	if (input_string[starthere]=='"')
	{
		//std::cout << "str detected"; //debug
		endcase = '"';	
		word += '"';	// make it so that it returns the fact that it is a string value
		starthere ++;	//if we dont increment, the while loop will instantly stop at the first quotation mark, which is kinda dumb lmao
	}	

	Index endofword = starthere;
	
	//go through the part of the input string, to collect the word
	while (input_string[endofword] != endcase)
	{
		there_just_was_an_antislash = false;

		//if we're working on a string, check for '\'
		//if (endcase == '"') there_just_was_an_antislash = input_string[endofword]=='\\';
		//check for next character, do a switch or something
		
		word += input_string[endofword];
		endofword ++;

		//end in case the string is already finished
		if (input_string.size()<=(endofword)) break;
	}

	//std::cout << "word = '" << word << "'\n" ; //debug
	//we also get the actual word found with the "word" variable reference
	return endofword + (endcase == '"');
	//if its in string mode, increment the end of the word to skip the quote
}

// string -> CommandType
CommandType cmdtext_get_cmdtype(String & cmd_firsttoken, const Array<String> & functions_names)
{
	String cmd_name = cmd_firsttoken;
	cmd_firsttoken = ""; //empty function resut

	#define GETCMD(text, cmdtype) if (cmd_name==text) return cmdtype;

	GETCMD("print", CMD_PRINT);
	GETCMD("say", 	CMD_SAY);
	//GETCMD("error",CMD_) 

	GETCMD("set",   CMD_SET);
	GETCMD("input", CMD_INPUT);
	GETCMD("init",	CMD_SETIFUNDEF);
	GETCMD("unref",   CMD_SET);

	GETCMD("jump",	CMD_JUMP);
	GETCMD("jumpif",CMD_JUMPIF);
	GETCMD("jumpunless",CMD_JUMPUNLESS);
	
	GETCMD("call",	CMD_CALL);
	GETCMD("return",CMD_RETURN);
	GETCMD("exit",	CMD_EXIT);

	//check functions name
	for (String funcname : functions_names)
	{
		//if the command token is the name of a function, then it's the call command
		//and the cmd_firsttoken is actually the name of the function
		if (cmd_name == funcname)
		{
			cmd_firsttoken = cmd_name; //get command data
			return CMD_CALL;
		}
	}

	//if no other cmd is recognised
	return CMD_EMPTY;

	#undef GETCMD
}

//string -> Value 
Value string_to_value(const String & input_string, Array<String> & variable_names)
{
	//case strings
	if (input_string[0] == '"')
	{
		String output_string = input_string;
		output_string.erase(0,1);
		return Value((String)output_string);
	}

	//case variables
	if (input_string.back() == 'v') return Value((int)stoi2(input_string, 0), false);

	//case numbers
	double output;
	if (get_number_from_string(input_string, output)) return Value(output);

	//test specific str -> value (const)
	#define TEST_STR(txt, val) if (input_string==txt) return Value(val);
	#define TXT_FORMAT(val) "\033[" + val + 'm'

	//constants
	TEST_STR("true", true);
	TEST_STR("false", false);
	TEST_STR("Undefined", Value());

	TEST_STR("endl", (String)"\n");
	TEST_STR("pi", (double)3.14159265359);

	//colors	
	TEST_STR("RED", 		(String)RED);
	TEST_STR("GREEN", 		(String)GREEN);
	TEST_STR("YELLOW", 		(String)YELLOW);
	TEST_STR("BLUE", 		(String)BLUE);
	TEST_STR("MAGENTA", 		(String)MAGENTA);
	TEST_STR("CYAN", 		(String)CYAN);
	TEST_STR("WHITE", 		(String)WHITE);
	TEST_STR("BLACK", 		(String)BLACK);
	TEST_STR("RESET", 		(String)RESET); //not a color, reset to default shell
	TEST_STR("DEFAULT",		(String)(TXT_FORMAT(TXT_DEFAULT)));
	TEST_STR("BOLD",		(String)(TXT_FORMAT(TXT_BOLD))	);
	TEST_STR("DARKER",		(String)(TXT_FORMAT(TXT_DARKER)));
	TEST_STR("UNDERLINED",		(String)(TXT_FORMAT(TXT_UNDERLINED)));
	TEST_STR("SETBACKGROUND",	(String)(TXT_FORMAT(TXT_SETBACKGROUND)));
	TEST_STR("STRIKETHROUGH",	(String)(TXT_FORMAT(TXT_STRIKETHROUGH)));

	//operators
	TEST_STR("+",	OPn_ADD		);
	TEST_STR("-",	OPn_SUB		);
	TEST_STR("*",	OPn_MUL		);
	TEST_STR("/",	OPn_DIV		);
	TEST_STR("%",	OPn_MOD		);
	TEST_STR("^",	OPn_POW		);
	TEST_STR(".",	OPl_listGET	);
	TEST_STR("and",	OPb_AND		);
	TEST_STR("&&",	OPb_AND		);
	TEST_STR("or",	OPb_OR		);
	TEST_STR("||",	OPb_OR		);
	TEST_STR("!",	OPb_NOT		);
	TEST_STR("not",	OPb_NOT		);
	TEST_STR("xor",	OPb_XOR		);
	TEST_STR("?",	OPb_COND	);
	TEST_STR("<",	OPc_strictINF	);
	TEST_STR(">",	OPc_strictSUP	);
	TEST_STR("<=",	OPc_equalINF	);
	TEST_STR(">=",	OPc_equalSUP	);
	TEST_STR("==",	OPc_EQUAL	);
	TEST_STR("~=",	OPc_roundEQUAL	);
	TEST_STR("!=",	OPc_UNEQUAL	);
	TEST_STR("sin",	OPn_SIN		);
	TEST_STR("cos",	OPn_COS		);
	TEST_STR("tan",	OPn_TAN		);
	TEST_STR("arcsin", OPn_ArcSIN	);
	TEST_STR("arccos", OPn_ArcCOS	);
	TEST_STR("arctan", OPn_ArcTAN	);
	TEST_STR("rand",OPn_RAND	);
	TEST_STR("abs",	OPn_ABS		);

	//higher level variable operators
	TEST_STR("ref",	OPv_REF		);
	TEST_STR("list",OPl_listCREATE	);
	TEST_STR("size",OPl_listSIZE	);
	TEST_STR("filledlist",OPl_listfillCREATE);
	TEST_STR("[", OPl_listSTART		);
	TEST_STR("]", OPl_listEND		);
	TEST_STR("(", OPtemp_parenthesis_open	);
	TEST_STR(")", OPtemp_parenthesis_close	);

	//keyword global var 
	TEST_STR("retval", OPgk_RETURNED);
	TEST_STR("varcount", OPgk_VARCOUNT);
	
	//check for custom found variable name
	repeat(variable_names.size())
	{
		if (input_string == variable_names[iterator])
		{
			return Value((int)iterator, false); // variable index i
		}
	}
	//a newfound variable name
	variable_names.push_back(input_string);

	return Value((int)(variable_names.size()-1), false);

	#undef TEST_STR
	#undef TXT_FORMAT
}

//string -> Value 
Value cmd_input_to_value(const String & input)
{
	//can it be a number?
	double output;
	if (get_number_from_string(input, output))
		return Value((double)output);

	//can it be a bool?
	else if (input=="True" or input=="true" or input=="TRUE")
		return Value(true);
	else if (input=="False" or input=="false" or input=="FALSE")
		return Value(false);
	//then make it string
	else    return Value((String)input);
}

// String code_line -> command object
void cmd_operators_flush(Array<OperatorType> & operator_stack, Command & newcmd, bool remove_parenthesis)
{
	while (!operator_stack.empty())
	{
		if (operator_stack.back()==OPtemp_parenthesis_open){
			if (remove_parenthesis) operator_stack.pop_back();
			break;
		}

		newcmd.append_expression(operator_stack.back());
		operator_stack.pop_back();		 
	}
}

Command create_command(const String & code_line, Index PC, Map<String, Index> balises, Array<String> & variable_names, const Array<String> & functions_names)
{
	//get the command type
	String commandname;
	Index next_word = get_word(code_line, 0, commandname);
	CommandType command_type = cmdtext_get_cmdtype(commandname, functions_names);

	//define the command
	Command newcmd = Command(command_type);

	//when it's a function call, by directly writing the func name
	// 'funcname <args>' => 'call "funcname" <args>'
	if (commandname!="") newcmd.append_expression(commandname);

	//define the command arguments
	String str_value;
	next_word = get_word(code_line, next_word, str_value);

	//jump <balise_name>
	if (command_type == CMD_JUMP)
	{
		str_value = get_last_word(code_line);
		
		//if its an actual word of a balise in this function
		if (!is_string_number(str_value) and balises.count(str_value))
		{
			int jump_amount = ((int)balises[str_value] - (int)PC);
			jump_amount -= (jump_amount>=0);//correction

			//TODO make it just change the last word of the code_line
			//to make it compatible with CMD_JUMPIF
			newcmd.append_expression(Value((double)jump_amount));
			return newcmd;
		}
	}

	/*/loop through the "words" of the code line
	while (str_value != "")
	{
		Value newval = string_to_value(str_value, variable_names);
		newcmd.append_expression(newval);
		next_word = get_word(code_line, next_word, str_value);
	}
	/*///loop through the "words" of the code line
	Array<OperatorType> operator_stack;
	bool last_was_operand = false;
	while (str_value != "")
	{
		Value newval = string_to_value(str_value, variable_names);

		bool is_list_start = (newval.val_operator == OPl_listSTART);
		bool is_list_end = (newval.val_operator == OPl_listEND);
		bool put_in_the_cmd = true;
		//if its an operator, put it on the opstack, unless its a self expression operator
		if (newval.val_type == VALUE_OPERATOR)
		{
			if (is_list_start)	
				newval.val_operator = OPtemp_parenthesis_open;
			else if (is_list_end)
				newval.val_operator = OPtemp_parenthesis_close;

			int op_input_count = op_get_input_numb(newval.val_operator);
			put_in_the_cmd = (op_input_count==OP_IS_OPERAND);

			//case (...operands) op(onearg) => next expression incoming
			if (op_input_count==1 and last_was_operand)
			{
				say("flush because ...) , op1(...")
				cmd_operators_flush(operator_stack, newcmd);
				put_in_the_cmd = false;
			}
			else
			//check illegal state : ..op(1) op(2)... like "... sin + ..."
			if (op_input_count>1 and not operator_stack.empty())
			if (op_get_input_numb(operator_stack.back())==1)
			{
				error(	"Error : Operator taking one arg (" << 
					get_OperatorString(operator_stack.back()) << 
					") was followed by Operator taking multiple args (" <<
					get_OperatorString(newval.val_operator) << 
				") the latter is therefor ignored");
			
				//next word
				next_word = get_word(code_line, next_word, str_value);
				continue;
			}
		}
		
		if (put_in_the_cmd)
		{
			//if two operands à la suite, then we just ended an expression
			//and going into the next, so we empty the operator_stack
			if (last_was_operand){
				//say("Operand Operand")
				cmd_operators_flush(operator_stack, newcmd);
			}
			
			newcmd.append_expression(newval);			
			last_was_operand = true;// !is_list_start and !is_list_end;
		}
		else {//Operator stack
			//case first operator
			if (operator_stack.size() == 0 and newval.val_operator !=OPtemp_parenthesis_close){
				operator_stack.push_back(newval.val_operator);
				last_was_operand = false;
			}
			//case '...operand (...'
			else if (newval.val_operator == OPtemp_parenthesis_open and last_was_operand){
				cmd_operators_flush(operator_stack, newcmd);
				last_was_operand = true;
			}
			//case ')'
			else if (newval.val_operator == OPtemp_parenthesis_close){
				cmd_operators_flush(operator_stack, newcmd, true);
				last_was_operand = true;
			}
			else{
				OperatorType op_incoming = newval.val_operator;
				OperatorType op_last = operator_stack.back();

				//flush all operator that have a higher priority than the incoming operator
				//say("Priority flush")
				while (op_get_priority(op_incoming) < op_get_priority(op_last) and op_last!=OPtemp_parenthesis_open)
				{
					newcmd.append_expression(operator_stack.back());
					operator_stack.pop_back();

					if (operator_stack.size()==0) break;
					else op_last = operator_stack.back();
				}
				operator_stack.push_back(newval.val_operator);

				last_was_operand = false;
			}
		}

		if (is_list_start)
			newcmd.append_expression(OPl_listSTART);
		else if (is_list_end)
			newcmd.append_expression(OPl_listEND);

		next_word = get_word(code_line, next_word, str_value);
	}
	//put all operators
	say("Last and Final Flush");
	cmd_operators_flush(operator_stack, newcmd, false);
	//*/

	//return the newly created command
	newcmd.debug_display_command();
	return newcmd;
}

