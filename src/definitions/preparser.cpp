#include "../preparser.hpp"

int find_nonstring_substr_in_command(const String & text_line, const String & substr, int start)
{
	bool is_in_string = false;
	int amount_of_substr = 0;
	char character;

	repeat_start (start, text_line.length())
	{
		character = text_line[iterator];
		//is_in_string update
		if (character=='"')
		{
			//if " and not in string, then we enter a string
			if (!is_in_string)
				is_in_string = true;
			//if " without \ before, then we go out of the string
			else if (text_line[iterator-1]!='\\')
				is_in_string = false;
		}
		
		if (!is_in_string and character==substr[amount_of_substr])
		{
			amount_of_substr++;

			if (amount_of_substr == substr.length()-1)
				return iterator - amount_of_substr + 1;
		}
		else
		{
			amount_of_substr = 0;
		}
	}
	return -1;
}

void remove_comments(CodeLines & func_code)
{
	#define delete_line() {say("remove line -\"" YELLOW << func_code[iterator] << RESET "\"-"); func_code.erase(func_code.begin() + iterator); iterator --; continue;}

	bool in_big_comment = false;

	repeat (func_code.size())
        {
                String & code_line = func_code[iterator];
		say("check func_code["<<iterator<<"] = '"YELLOW<<func_code[iterator]<<RESET"'");
		
		//big comments
		int bigcomment = find_nonstring_substr_in_command(code_line, BIGCOM_STR);
		say("got bigcomment at : " << bigcomment);
		if (bigcomment!=-1)
		{
			in_big_comment = !in_big_comment;

			//valid command ###start of big comment -> valid command
			if (in_big_comment)
				code_line.erase(code_line.begin()+bigcomment, code_line.end());
			// end of ### big comment bloc
			else delete_line();
		}
		else if (in_big_comment) delete_line();
		
		//basic comment
		int comment_start = find_nonstring_substr_in_command(code_line, COM_STR);
		if (comment_start != -1) code_line.erase(code_line.begin()+comment_start, code_line.end());

                //case of ignore code line
		trim(code_line);
                if (code_line=="") delete_line()
	}
	#undef delete_line
}

void preparser_command_add_spaces(String & code_line)
{
	//TODO add spaces between things
}