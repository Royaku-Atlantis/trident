#include "../trident.hpp"

String valuetype_string(ValueType ValType)
{
	switch (ValType)
	{
		case VALUE_UNDEF: return "Undef";
		case VALUE_OPERATOR: return "Op";
		case VALUE_NUMB: return "Numb";
		case VALUE_BOOL: return "Bool";
		case VALUE_VARIABLE: return "Var";
		case VALUE_VAREFERENCE: return "VarRef";
		case VALUE_STRING: return "Str";
		default : return "INVALID_TYPE";
		//case VALUE_VALTYPECOUNT:
	}
}


String commandtype_string(CommandType CmdType)
{
	switch (CmdType)
	{
		case CMD_EMPTY: return "EMPTY"; 
		case CMD_PRINT: return "PRINT"; 
		case CMD_SAY: return "SAY"; 
		case CMD_SET: return "SET"; 
		case CMD_INPUT: return "INPUT"; 
		case CMD_SETIFUNDEF: return "SETIFUNDEF"; 
		case CMD_UNREF: return "UNREF";
		case CMD_JUMP: return "JUMP"; 
		case CMD_JUMPIF: return "JUMPIF";
		case CMD_JUMPUNLESS: return "CMD_JUMPUNLESS";
		case CMD_CALL: return "CALL"; 
		case CMD_EXIT: return "EXIT"; 
		case CMD_RETURN: return "RETURN";
		default:
			if (CmdType >= CMD_NUMBEROFCOMMANDS)
				return "CMD["+std::to_string(CmdType)+"]:INVALID_INDEX";
			else 
				return "CMD["+std::to_string(CmdType)+"]:Forgotten in commandtype_string()";
	}
}

int op_get_input_numb(OperatorType Op)
{
	switch (Op)
	{
		case OPb_NOT: case OPn_ABS: case OPv_REF: 
		case OPn_SIN: case OPn_COS: case OPn_TAN: case OPn_ArcSIN: case OPn_ArcCOS: case OPn_ArcTAN:
		case OPl_listCREATE: case OPl_listSIZE:
			return 1;

		case OPn_ADD: case OPn_SUB: case OPn_MUL: case OPn_DIV: case OPn_MOD: case OPn_POW:
		case OPb_AND: case OPb_OR: case OPb_XOR:
		case OPc_strictINF: case OPc_strictSUP: case OPc_equalINF: case OPc_equalSUP: case OPc_EQUAL: case OPc_roundEQUAL: case OPc_UNEQUAL:
		case OPn_RAND: case OPl_listGET:
		 case OPl_listfillCREATE:
			return 2; 

		case OPb_COND:
			return 3;

		case OPgk_VARCOUNT: case OPgk_RETURNED:
		case OPl_listSTART: case OPl_listEND:
			return OP_IS_OPERAND;

		default: return 0;
	}
}

int op_get_priority(OperatorType Op)
{
	switch (Op)
	{
		//zero argument operator
		case OPtemp_parenthesis_open: case OPtemp_parenthesis_close: 
		case OPl_listSTART: case OPl_listEND:
		case OPgk_RETURNED: case OPgk_VARCOUNT:
			return 11;

		//single argument operator
		case OPn_SIN: case OPn_COS: case OPn_TAN: case OPn_ArcSIN: case OPn_ArcCOS: case OPn_ArcTAN:
		case OPn_ABS: case OPb_NOT:
			return 10;

		case OPv_REF: 
		case OPl_listSIZE: case OPl_listGET:
			return 9;

		case OPn_POW:
			return 8;

		case OPn_MUL: case OPn_DIV: case OPn_MOD:
			return 7;		

		case OPn_ADD: case OPn_SUB:
			return 6;

		case OPc_strictINF: case OPc_strictSUP: case OPc_equalINF: case OPc_equalSUP:
			return 5;
		
		case OPc_EQUAL: case OPc_roundEQUAL: case OPc_UNEQUAL:
			return 4;

		case OPb_AND:
			return 3;
		
		case OPb_OR: case OPb_XOR:
			return 2;
		case OPn_RAND:
		case OPb_COND:
			return 1;

		case OPl_listCREATE: case OPl_listfillCREATE:
		case OP_EMPTY:
		default:
			return 0;   
	}
}