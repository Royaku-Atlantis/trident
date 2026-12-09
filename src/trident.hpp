#ifndef TRIDENT_HEADER
#define TRIDENT_HEADER

//generalist local library
#include "general.hpp"

//#define DEBUGINFO
//#define DEBUGINFO_DEEP

//define types
#define CodeLines Array<String>

//enums :
enum ValueType : unsigned int {
        //Behavioral Value types
        VALUE_UNDEF, VALUE_OPERATOR, 
        //basic primitives
        VALUE_NUMB, VALUE_BOOL, 
        //primitives variables
        VALUE_VARIABLE, VALUE_VAREFERENCE, 
        
        //higher level (more then 8 byte, therfore, its with a pointer) 
        VALUE_STRING,
        VALUE_LIST,

        VALUE_VALTYPECOUNT //get the max idx to dynamically create new object types in trident
};


enum OperatorType : unsigned char 
{OP_EMPTY, 
        //Basic Numbers operands
        OPn_ADD, OPn_SUB, OPn_MUL, OPn_DIV, OPn_MOD, OPn_POW,
        //trigonometry
        OPn_SIN, OPn_COS, OPn_TAN, OPn_ArcSIN, OPn_ArcCOS, OPn_ArcTAN,
        //Booleans
        OPb_AND, OPb_OR, OPb_NOT, OPb_XOR, 
        //Comparator
        OPc_strictINF, OPc_strictSUP, OPc_equalINF, OPc_equalSUP, 
        OPc_EQUAL, OPc_roundEQUAL, OPc_UNEQUAL, 
        //peculiar operator
        OPn_RAND, OPb_COND, OPn_ABS, 
        //object and variable management
        OPv_REF, OPl_listGET, 
        //list operators
        OPl_listSTART, OPl_listEND,
        OPl_listCREATE, OPl_listfillCREATE,
        OPl_listSIZE,

        //global variable/function/key word
        OPgk_RETURNED, OPgk_VARCOUNT,

        OPtemp_parenthesis_open, OPtemp_parenthesis_close,
        OP_COUNT
};

enum CommandType : char {
        CMD_EMPTY, CMD_INIT,
        CMD_PRINT, CMD_SAY, 
        CMD_SET, CMD_INPUT, CMD_SETIFUNDEF, CMD_UNREF,
        CMD_JUMP, CMD_JUMPIF, CMD_JUMPUNLESS,
        CMD_CALL, CMD_EXIT, CMD_RETURN,
CMD_NUMBEROFCOMMANDS
};


String valuetype_string(ValueType);
String commandtype_string(CommandType);

#define OP_IS_OPERAND -1
int op_get_input_numb(OperatorType);
int op_get_priority(OperatorType); //0 low priority

// declaration of everything
#include "values.hpp"
#include "expressions.hpp"
#include "arguments.hpp"
#include "commands.hpp"
#include "preparser.hpp"
#include "parser.hpp"
#include "functions.hpp"
#include "executer.hpp"

#endif //TRIDENT_HEADER