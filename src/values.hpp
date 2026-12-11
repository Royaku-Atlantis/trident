#pragma once
#include "trident.hpp"

//trident settings

void print_error(const String & errortext); //GLOBAL_ErrorTellProgrammer

// enum OperatorType : unsigned char {OP_EMPTY, OPn_ADD, OPn_MUL, OPn_DIV, OPn_SUB, OPn_MOD, OPl_listGET, OPb_AND, OPb_OR, OPb_NOT, OPb_XOR, OPb_COND};
String get_OperatorString(OperatorType c_operator);

String get_value_color(ValueType vtype); //VALUE_UNDEF, VALUE_NUMB, VALUE_BOOL, VALUE_STRING, VALUE_VARIABLE, VALUE_OPERATOR, VALUE_VALTYPECOUNT

struct Value{
        union {
                double val_numb;
                bool val_bool;
                int val_variable;
                OperatorType val_operator;
                
                //higher level val types
                String * val_string;
                Array<Value> * val_list;
        };

        ValueType val_type;

        Value (); //VALUE_UNDEF
        Value (Value const& val); //constructor by copy
        ~Value ();

        //constructors by Value Type
        Value (double value_numb);
        Value (bool value_bool);
        Value (const String & value_string);
        Value (int value_variable, bool is_reference);
        Value (OperatorType value_operator);
        Value (const Array<Value> & value_list);

        //Value affectation, fix memmory bs with strings
        Value& operator = (const Value & new_value);

        //void setTo (double value_numb);
        //void setTo (bool value_bool);
        //void setTo (String value_string);
        //void setTo (int value_variable);
        //void setTo (OperatorType value_operator);

        //Value as (Value type) -> switch
        //use it in operator overloads, with a new function AnyValueHaveValueType(VALUETYPECONSTANTE, VAL1, VAL2)

        String string() const;
        void describe() const; //for debug {VAL_TYPE, value.string()}
        double get_asnumber() const;
        bool get_asbool() const;

        Value get_var_data() const;//global_variable_acessor

        operator std::string() const;
        friend std::ostream& operator<<(std::ostream& out, const Value & thisval);
};

//input : a Value
//if the Value is a variable, it transforms it into the Value it holds
void un_variable(Value & val);
void un_variable_maintain_reference(Value & val);
Value variable_to_reference(Value val);

//Value operators overloading
Value operator +        (Value Val1, Value Val2);
Value operator -        (Value Val1, Value Val2);
Value operator /        (Value Val1, Value Val2);
Value operator *        (Value Val1, Value Val2);
Value operator %        (Value Val1, Value Val2);
Value operator or       (Value Val1, Value Val2);
Value operator and      (Value Val1, Value Val2);
Value operator xor      (Value Val1, Value Val2);
Value operator !        (Value Val1);
Value operator ==       (Value Val1, Value Val2);
Value operator !=       (Value Val1, Value Val2);
Value operator >=       (Value Val1, Value Val2);
Value operator <=       (Value Val1, Value Val2);
Value operator >        (Value Val1, Value Val2);
Value operator <        (Value Val1, Value Val2);

//random
Value value_power(Value Val1, Value Val2);
Value round_equal(Value Val1, Value Val2);
Value value_random_range(Value Val1, Value Val2);
Value abs(Value Val1);

//list
Value value_list_create(int size, Value fillvalue = Value());
Value value_list_getsize(Value Val1);
Value value_list_getelem(Value Val1, Value Val2);

//trigo
Value value_sin(Value Val1);
Value value_cos(Value Val1);
Value value_tan(Value Val1);
Value value_arcsin(Value Val1);
Value value_arccos(Value Val1);
Value value_arctan(Value Val1);
//OPn_SIN, OPn_COS, OPn_TAN, OPn_ArcSIN, OPn_ArcCOS, OPn_ArcTAN,

String value_array_to_string(const Array<Value> & array);
String operator_array_to_string(const Array<OperatorType> & array);