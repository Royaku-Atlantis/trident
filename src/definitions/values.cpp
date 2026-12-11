#include "../trident.hpp"
#include "../values.hpp"

    /*----------------------------------------------------------*/
   /* ╗ ╗ ╦═╗ ╦   ╗ ╗ ╦═╕ ╔═╗    ╦╦╗ ╦═╕ ═╦═ ╗ ╗ ╔═╗ ╦═╗ ╔═╗   */
  /*  ║ ║ ╠═╣ ║   ║ ║ ╠═  ╚═╗    ║╨║ ╠═   ║  ╠═╣ ║ ║ ║ ║ ╚═╗  */
 /*    V  ╝ ╝ ╩═╛ ╚═╝ ╩═╛ ╚═╝    ╩ ╩ ╩═╛  ╩  ╝ ╝ ╚═╝ ╩═╝ ╚═╝ */
/*----------------------------------------------------------*/
Value::Value() : val_bool(false)
{
        val_type = VALUE_UNDEF;
        #ifdef DEBUGINFO
                say("create Undef");
        #endif
}

//constructor by copy
Value::Value(const Value & val)
{
        val_type = val.val_type;
         
        #ifdef DEBUGINFO_DEEP
        say("create with copy value:'" << val_variable << '\'');
        #endif

        switch(val_type){
                case VALUE_NUMB:
                        val_numb = val.val_numb;
                        return;
                case VALUE_BOOL:
                        val_bool = val.val_bool;
                        return;
                case VALUE_STRING:
                        val_string = new String(*val.val_string);
                        return;
                case VALUE_LIST:
                        val_list = new Array<Value>(*val.val_list);
                        return;
                case VALUE_VARIABLE:
                case VALUE_VAREFERENCE:
                        val_variable = val.val_variable;
                        return;
                case VALUE_OPERATOR:
                        val_operator = val.val_operator;
                        return;
                case VALUE_UNDEF:
                        val_type = VALUE_UNDEF;
                        val_bool = false;
                        return;
                default:
                        error("Value::Value(const Value & val) : val_type Is Unknown");
                        val_type = VALUE_UNDEF;
                        val_bool = false;
                        return;
        }
}

Value::~Value()
{       

        #ifdef DEBUGINFO_DEEP
        if (val_type==VALUE_STRING)
                say("destroy string with value:" << *val_string);
        else
                say("destroy value");
        #endif

        if (val_type==VALUE_STRING)
                //val_string->~basic_string();
                delete val_string;

        if (val_type==VALUE_LIST)
                delete val_list;
}

//Constructors of each type
Value::Value (double value_numb)
{
        val_type = VALUE_NUMB;
        val_numb = value_numb;
        #ifdef DEBUGINFO
                say("create numb:"<< value_numb);
        #endif
}

Value::Value (bool value_bool)
{
        val_type = VALUE_BOOL;
        val_bool = value_bool;
        #ifdef DEBUGINFO
                say("create bool:" << (value_bool));
        #endif
}

Value::Value (int value_variable, bool is_reference)
{
        if (is_reference)
        {
                val_type = VALUE_VAREFERENCE;
                val_variable = value_variable + global_executer_acessor->get_var_offset();
        }
        else
        {
                val_type = VALUE_VARIABLE;
                val_variable = value_variable;
                #ifdef DEBUGINFO 
                say("create varid:" << to_string(value_variable));
                #endif
        }
}

Value::Value (OperatorType value_operator)
{
        val_type = VALUE_OPERATOR;
        val_operator = value_operator;
        #ifdef DEBUGINFO
        say("create operator:" << get_OperatorString(value_operator));
        #endif
}

Value::Value (const String & value_string)
{
        val_type = VALUE_STRING;
        val_string = new std::string(value_string);
}

Value::Value (const Array<Value> & value_list)
{
        val_type = VALUE_LIST;
        val_list = new Array<Value>(value_list);
}

//Value affectation, fix memmory bs with strings
Value& Value::operator = (const Value & new_value)
{
        //delete the local higher level value to hold the new value
        if (val_type == VALUE_STRING)
                delete val_string;
        else if (val_type == VALUE_LIST)
                delete val_list;

        //DEBUG case variable, to get the value it itself holds
        if (new_value.val_type == VALUE_UNDEF)
        say("Value = <Undefined>");
        
        val_type = new_value.val_type;

        switch (val_type)
        {
                case VALUE_BOOL:
                        val_bool = new_value.val_bool;
                        break;
                case VALUE_NUMB:
                        val_numb = new_value.val_numb;
                        break;
                case VALUE_OPERATOR:
                        val_operator = new_value.val_operator;
                        break;
                case VALUE_VARIABLE:
                        val_variable = new_value.val_variable;
                        break;
                case VALUE_VAREFERENCE:
                        val_variable = new_value.val_variable;
                        break;
                case VALUE_STRING:
                        val_string = new String( *(new_value.val_string)); 
                        break;
                case VALUE_LIST:
                        val_list = new Array<Value>(*(new_value.val_list)); 
                        break;
                case VALUE_UNDEF:
                default:
                        //go endefine, or do nothing, depending of "Setmode undefined ..."
                        break;
        }       
        //thanks compiler for telling it off ;)
        return *this;
}

//to display the Value
String Value::string() const
{
        #define IF(ValEnum) if (val_type==ValEnum)

        IF (VALUE_NUMB)
                return double_to_trimmed_string(val_numb);
        IF (VALUE_BOOL)
                return (val_bool)? "True" : "False";

        IF (VALUE_VARIABLE)
                //"Vindex["+std::to_string(val_variable) + "]:" +
                return global_executer_acessor->get_var(val_variable).string();
        IF (VALUE_VAREFERENCE)
                //"Vindex["+std::to_string(val_variable) + "]:" +
                return global_executer_acessor->get_var_abs(val_variable).string();

        IF (VALUE_STRING)
                return (* val_string);
        IF (VALUE_LIST)
        {
                String list_as_string = "[";
                bool is_first_elem = true;
        
                for (Value val : * val_list)
                {
                        if (!is_first_elem) 
                                list_as_string += ",";

                        list_as_string += val.string();

                        is_first_elem = false;
                }
                list_as_string += "]";
                return list_as_string;
        }

        IF (VALUE_OPERATOR)
                return get_OperatorString(val_operator);
        IF (VALUE_UNDEF)
                return "Undefined";
                
        return "Undescribable"; //if no string() defined for this Type

        #undef IF
}

void Value::describe() const
{
        std::cout <<"{type="<< valuetype_string(val_type);

        if (val_type==VALUE_VAREFERENCE)
                std::cout <<", hold var["<< val_variable <<"]=" << string() <<"}";
        else if (val_type==VALUE_VARIABLE)
                std::cout <<", var["<< val_variable <<"]=" << string() <<"}";
        else
                std::cout <<", val=" << string() <<"}";
}

double Value::get_asnumber() const
{
        if (val_type==VALUE_BOOL) return (double) val_bool;
        if (val_type==VALUE_NUMB) return val_numb;
        if (val_type==VALUE_STRING) return val_string->size();
        if (val_type==VALUE_VARIABLE) return get_var_data().get_asnumber();
        return 0;
}
bool Value::get_asbool() const
{
        if (val_type==VALUE_BOOL) return val_bool;
        if (val_type==VALUE_NUMB) return val_numb <= 0;
        if (val_type==VALUE_STRING) return 0 != val_string->size();
        if (val_type==VALUE_VARIABLE) return get_var_data().get_asbool();

        return false;
}

    /*------------------------------------------------------------------*/
   /* ╗ ╗ ╦═╗ ╦   ╗ ╗ ╦═╕ ╔═╗    ╔═╗ ╦═╗ ╦═╕ ╦═╗ ╦═╗ ═╦═ ╔═╗ ╦═╗ ╔═╗   */
  /*  ║ ║ ╠═╣ ║   ║ ║ ╠═  ╚═╗    ║ ║ ╠═╝ ╠═  ╠═╝ ╠═╣  ║  ║ ║ ╠═╝ ╚═╗  */
 /*    V  ╝ ╝ ╩═╛ ╚═╝ ╩═╛ ╚═╝    ╚═╝ ╝   ╩═╛ ╝ ╚ ╝ ╝  ╩  ╚═╝ ╝ ╚ ╚═╝ */
/*------------------------------------------------------------------*/
//operation overloading
Value operator + (Value Val1, Value Val2)
{
        un_variable(Val1); un_variable(Val2);
        switch(AND(Val1.val_type, Val2.val_type))
        {
                //regular addition
                case AND(VALUE_NUMB,VALUE_NUMB):
                case AND(VALUE_NUMB,VALUE_BOOL):
                case AND(VALUE_BOOL,VALUE_NUMB):
                case AND(VALUE_BOOL,VALUE_BOOL):
                        return Value((double)(Val1.get_asnumber() + Val2.get_asnumber()));

                default:
                        //concatanate if any of them is a string
                        if (Val1.val_type == VALUE_STRING or Val2.val_type == VALUE_STRING)
                                return Val1.string() + Val2.string();
                        
                        //because variables are yet to be supported
                        if (Val1.val_type == VALUE_VARIABLE or Val2.val_type == VALUE_VARIABLE)
                                print_error("variable addition not yet supported");

                        //if all have failed, return undefined Value
                        return Value();
        }
}

Value operator - (Value Val1, Value Val2)
{
        un_variable(Val1); un_variable(Val2);
        switch(AND(Val1.val_type, Val2.val_type))
        {
                //regular substraction
                case AND(VALUE_NUMB,VALUE_NUMB):
                case AND(VALUE_NUMB,VALUE_BOOL):
                case AND(VALUE_BOOL,VALUE_NUMB):
                case AND(VALUE_BOOL,VALUE_BOOL):
                        return Value((double)(Val1.get_asnumber() - Val2.get_asnumber()));
                
                //like subtracting with a string, or something
                default:
                        //because variables are yet to be supported
                        if (Val1.val_type == VALUE_VARIABLE or Val2.val_type == VALUE_VARIABLE)
                                print_error("variable addition not yet supported");

                        //undefined
                        return Value();
        }
}

Value operator / (Value Val1, Value Val2)
{
        un_variable(Val1); un_variable(Val2);
        switch (AND(Val1.val_type, Val2.val_type))
        {
                //regular division
                case AND(VALUE_NUMB, VALUE_NUMB):
                case AND(VALUE_NUMB, VALUE_BOOL):
                case AND(VALUE_BOOL, VALUE_NUMB):
                case AND(VALUE_BOOL, VALUE_BOOL):
                        if (Val2.get_asnumber() == 0)
                                return Value(); //cant have division by 0, return Undefined Value if its the case
                        return Value((double)(Val1.get_asnumber() / Val2.get_asnumber()));

                default:
                        return Value();
        }
}

Value operator * (Value Val1, Value Val2)
{
        un_variable(Val1); un_variable(Val2);
        switch (AND(Val1.val_type, Val2.val_type))
        {
                //regular multiplications
                case AND(VALUE_NUMB, VALUE_NUMB):
                case AND(VALUE_NUMB, VALUE_BOOL):
                case AND(VALUE_BOOL, VALUE_NUMB):
                case AND(VALUE_BOOL, VALUE_BOOL):
                        return Value((double)(Val1.get_asnumber() * Val2.get_asnumber()));
                
                // multiply string : "ca" * 2 = "caca"
                case AND(VALUE_NUMB, VALUE_STRING):
                case AND(VALUE_BOOL, VALUE_STRING):
                        return string_multip(*Val2.val_string, Val1.get_asnumber());
                case AND(VALUE_STRING, VALUE_NUMB):
                case AND(VALUE_STRING, VALUE_BOOL):
                        return string_multip(*Val1.val_string, Val2.get_asnumber());

                default:
                        //undefined
                        return Value();
        }
}

Value operator % (Value Val1, Value Val2)
{
        un_variable(Val1); un_variable(Val2);
        switch (AND(Val1.val_type, Val2.val_type))
        {
                //regular multiplications
                case AND(VALUE_NUMB, VALUE_NUMB):
                case AND(VALUE_NUMB, VALUE_BOOL):
                case AND(VALUE_BOOL, VALUE_NUMB):
                case AND(VALUE_BOOL, VALUE_BOOL):
                        return Value((double)(modulo(Val1.get_asnumber(), Val2.get_asnumber())) );

                default:
                        //undefined
                        return Value();
        }
}

Value operator or (Value Val1, Value Val2)
{
        un_variable(Val1); un_variable(Val2);
        switch (AND(Val1.val_type, Val2.val_type))
        {
                //regular logic "or"
                case AND(VALUE_NUMB, VALUE_NUMB):
                case AND(VALUE_NUMB, VALUE_BOOL):
                case AND(VALUE_BOOL, VALUE_NUMB):
                case AND(VALUE_BOOL, VALUE_BOOL):
                        return Value((bool)(Val1.get_asbool() || Val2.get_asbool()));

                default:
                        //undefined
                        return Value();
        }
}

Value operator and (Value Val1, Value Val2)
{
        un_variable(Val1); un_variable(Val2);
        switch (AND(Val1.val_type, Val2.val_type))
        {
                //regular logic "or"
                case AND(VALUE_NUMB, VALUE_NUMB):
                case AND(VALUE_NUMB, VALUE_BOOL):
                case AND(VALUE_BOOL, VALUE_NUMB):
                case AND(VALUE_BOOL, VALUE_BOOL):
                        return Value((bool)(Val1.get_asbool() and Val2.get_asbool()));

                default:
                        //undefined
                        return Value();
        }
}

Value operator xor (Value Val1, Value Val2)
{
        un_variable(Val1); un_variable(Val2);
        switch (AND(Val1.val_type, Val2.val_type))
        {
                //regular logic "or"
                case AND(VALUE_NUMB, VALUE_NUMB):
                case AND(VALUE_NUMB, VALUE_BOOL):
                case AND(VALUE_BOOL, VALUE_NUMB):
                case AND(VALUE_BOOL, VALUE_BOOL):
                        return Value((bool)(Val1.get_asbool() xor Val2.get_asbool()));

                default:
                        //undefined
                        return Value();
        }
}

Value operator ! (Value Val1)
{
        un_variable(Val1);
        if (Val1.val_type == VALUE_NUMB or Val1.val_type == VALUE_BOOL)
                return Value((bool)(!Val1.get_asbool()));
        return Value();
}

Value operator == (Value Val1, Value Val2)
{
        un_variable(Val1); un_variable(Val2);

        if (Val1.val_type != Val2.val_type) return Value(false);

        switch (Val1.val_type)
        {
                case VALUE_UNDEF:
                        return true; //they both 
                case VALUE_NUMB:
                        return Val1.val_numb == Val2.val_numb ; 
                case VALUE_BOOL:
                        return Val1.val_bool == Val2.val_bool ; 
                case VALUE_STRING:
                        return (* Val1.val_string) == (* Val2.val_string); 
                case VALUE_VARIABLE: //VARIABLE no need to be be Implemented (un_variable)
                case VALUE_OPERATOR:
                default :
                        return Value ();
        }
}

Value operator != (Value Val1, Value Val2)
{
        un_variable(Val1); un_variable(Val2);

        if (Val1.val_type != Val2.val_type) return Value(true);

        return Value( !(Val1 == Val2));
}

Value operator >= (Value Val1, Value Val2)
{
        un_variable(Val1); un_variable(Val2);
        switch (AND(Val1.val_type, Val2.val_type))
        {
                //regular logic "or"
                case AND(VALUE_NUMB, VALUE_NUMB):
                case AND(VALUE_NUMB, VALUE_BOOL):
                case AND(VALUE_BOOL, VALUE_NUMB):
                case AND(VALUE_BOOL, VALUE_BOOL):
                        return Value(Val1.get_asnumber() >= Val2.get_asnumber());

                default:
                        //undefined
                        return Value();
        }
}

Value operator <= (Value Val1, Value Val2)
{
        un_variable(Val1); un_variable(Val2);
        switch (AND(Val1.val_type, Val2.val_type))
        {
                //regular logic "or"
                case AND(VALUE_NUMB, VALUE_NUMB):
                case AND(VALUE_NUMB, VALUE_BOOL):
                case AND(VALUE_BOOL, VALUE_NUMB):
                case AND(VALUE_BOOL, VALUE_BOOL):
                        return Value(Val1.get_asnumber() <= Val2.get_asnumber());

                default:
                        //undefined
                        return Value();
        }
}

Value operator > (Value Val1, Value Val2)
{
        un_variable(Val1); un_variable(Val2);
        switch (AND(Val1.val_type, Val2.val_type))
        {
                //regular logic "or"
                case AND(VALUE_NUMB, VALUE_NUMB):
                case AND(VALUE_NUMB, VALUE_BOOL):
                case AND(VALUE_BOOL, VALUE_NUMB):
                case AND(VALUE_BOOL, VALUE_BOOL):
                        return Value(Val1.get_asnumber() > Val2.get_asnumber());

                default:
                        //undefined
                        return Value();
        }
}

Value operator < (Value Val1, Value Val2)
{
        un_variable(Val1); un_variable(Val2);
        switch (AND(Val1.val_type, Val2.val_type))
        {
                //regular logic "or"
                case AND(VALUE_NUMB, VALUE_NUMB):
                case AND(VALUE_NUMB, VALUE_BOOL):
                case AND(VALUE_BOOL, VALUE_NUMB):
                case AND(VALUE_BOOL, VALUE_BOOL):
                        return Value(Val1.get_asnumber() < Val2.get_asnumber());

                default:
                        //undefined
                        return Value();
        }
}

//operator functions
Value value_power(Value Val1, Value Val2)
{
        un_variable(Val1); un_variable(Val2);
        switch (AND(Val1.val_type, Val2.val_type))
        {
                //regular logic "or"
                case AND(VALUE_NUMB, VALUE_NUMB):
                case AND(VALUE_NUMB, VALUE_BOOL):
                case AND(VALUE_BOOL, VALUE_NUMB):
                case AND(VALUE_BOOL, VALUE_BOOL):
                        return Value( std::pow(Val1.get_asnumber(), Val2.get_asnumber()));

                default:
                        //undefined
                        return Value();
        }  
}

Value round_equal(Value Val1, Value Val2)
{
        un_variable(Val1); un_variable(Val2);
        switch (AND(Val1.val_type, Val2.val_type))
        {
                //regular logic "or"
                case AND(VALUE_NUMB, VALUE_NUMB):
                case AND(VALUE_NUMB, VALUE_BOOL):
                case AND(VALUE_BOOL, VALUE_NUMB):
                case AND(VALUE_BOOL, VALUE_BOOL):
                        return Value( (bool)( std::abs(Val1.get_asnumber()-Val2.get_asnumber()) < 1 ));

                case AND(VALUE_STRING, VALUE_STRING):
                        //test, but count maj and min as the same thing
                        //maybe a more advenced algorithm to make shit easier
                default:
                        //undefined
                        return Value();
        }
}

Value value_random_range(Value Val1, Value Val2)//OPn_RAND
{       
        un_variable(Val1); un_variable(Val2);
        switch (AND(Val1.val_type, Val2.val_type))
        {
                //regular logic "or"
                case AND(VALUE_NUMB, VALUE_NUMB):
                case AND(VALUE_NUMB, VALUE_BOOL):
                case AND(VALUE_BOOL, VALUE_NUMB):
                        return Value((double)random_range(Val1.get_asnumber(), Val2.get_asnumber()));

                case AND(VALUE_BOOL, VALUE_BOOL):
                        //if both bool have the same value, then no random needs to take place
                        if (Val1.val_bool == Val2.val_bool) return Value((bool)Val1.val_bool);
                        // true false random = coinflip
                        return Value((bool)(rand()%2));

                default:
                        return Value();
        }
}

//Value value_is_undef

//operator trig functions
Value value_sin(Value Val1){ //OPn_SIN  
        un_variable(Val1);
        
        //if angle mode is in degree, convert the degree input to radian
        double angle = Val1.get_asnumber();
        if (global_executer_acessor->mode_angle == MODE_ANGLE_DEG)
               angle*=ToRadians; 

        switch (Val1.val_type)
        {
                case VALUE_NUMB:
                //case VALUE_BOOL:
                        return Value((double)sin(angle));
                default:
                        return Value();
        }
}
Value value_cos(Value Val1){ //OPn_COS
        un_variable(Val1);
        
        //if angle mode is in degree, convert the degree input to radian
        double angle = Val1.get_asnumber();
        if (global_executer_acessor->mode_angle == MODE_ANGLE_DEG)
               angle*=ToRadians; 

        switch (Val1.val_type)
        {
                case VALUE_NUMB:
                //case VALUE_BOOL:
                        return Value((double)cos(angle));
                default:
                        return Value();
        }
}
Value value_tan(Value Val1){       
        un_variable(Val1);
        
        //if angle mode is in degree, convert the degree input to radian
        double angle = Val1.get_asnumber();
        if (global_executer_acessor->mode_angle == MODE_ANGLE_DEG)
               angle*=ToRadians; 

        switch (Val1.val_type)
        {
                case VALUE_NUMB:
                //case VALUE_BOOL:
                        return Value((double)tan(angle));
                default:
                        return Value();
        }
}
Value value_arcsin(Value Val1){//OPn_ArcSIN
        un_variable(Val1);
        
        //if angle mode is in degree, convert the degree input to radian
        double angle = Val1.get_asnumber();
        if (global_executer_acessor->mode_angle == MODE_ANGLE_DEG)
               angle*=ToRadians; 

        switch (Val1.val_type)
        {
                case VALUE_NUMB:
                //case VALUE_BOOL:
                        return Value((double)asin(angle));
                default:
                        return Value();
        }
}
Value value_arccos(Value Val1){//OPn_ArcCOS    
        un_variable(Val1);
        
        //if angle mode is in degree, convert the degree input to radian
        double angle = Val1.get_asnumber();
        if (global_executer_acessor->mode_angle == MODE_ANGLE_DEG)
               angle*=ToRadians; 

        switch (Val1.val_type)
        {
                case VALUE_NUMB:
                //case VALUE_BOOL:
                        return Value((double)acos(angle));
                default:
                        return Value();
        }
}
Value value_arctan(Value Val1){//OPn_ArcTAN  
        un_variable(Val1);
        
        //if angle mode is in degree, convert the degree input to radian
        double angle = Val1.get_asnumber();
        if (global_executer_acessor->mode_angle == MODE_ANGLE_DEG)
               angle*=ToRadians; 

        switch (Val1.val_type)
        {
                case VALUE_NUMB:
                //case VALUE_BOOL:
                        return Value((double)atan(angle));
                default:
                        return Value();
        }
}

Value abs(Value Val1)
{
        un_variable(Val1);
        switch (Val1.val_type)
        {
                case VALUE_NUMB:
                case VALUE_BOOL:
                        return Value((double)std::abs(Val1.get_asnumber()));
                default:
                        return Value();
        }
}

Value value_list_create(int size, Value fillvalue)
{
        un_variable(fillvalue);
        if (size<=0)
        {
                return Array<Value>(0);
        }

        return Array<Value>(size, fillvalue);
}
Value value_list_getsize(Value Val1)
{
        un_variable(Val1);
        switch (Val1.val_type)
        {
                case VALUE_LIST:
                        return Value((double)Val1.val_list->size());
                default:
                        return Value();
        }
}

Value value_list_getelem(Value Val1, Value Val2)
{
        un_variable(Val1);
        un_variable(Val2);

        switch (AND(Val1.val_type, Val2.val_type))
        {
                case AND(VALUE_LIST, VALUE_NUMB):
                case AND(VALUE_LIST, VALUE_BOOL):
                        if ((Val1.val_list->size()==0)
                        or (Val1.val_list->size()<=Val2.get_asnumber())) 
                                return Value();
                        return Val1.val_list->at(Val2.get_asnumber());

                case AND(VALUE_NUMB, VALUE_LIST):
                case AND(VALUE_BOOL, VALUE_LIST):
                        if ((Val2.val_list->size()==0)
                        or (Val2.val_list->size()<=Val1.get_asnumber()))
                                return Value();
                        return Val2.val_list->at(Val1.get_asnumber());

                case AND(VALUE_LIST, VALUE_LIST): //list_to_brows [list of indexes]
                        if (Val1.val_list->size()==0) return Value();
                        else
                        {
                                for (Value index : *Val2.val_list)
                                {
                                        //if we reach an element in Val1 that isnt a list, yet Val2 ask for more, return Undefined
                                        if ((Val1.val_type != VALUE_LIST)
                                        //if the index in the list of index is at any point beyond the size of the Val1 size, then Undefined
                                        or (Val1.val_list->size()<=index.get_asnumber())) 
                                                return Value();

                                        //go next in data depth
                                        Val1 = Val1.val_list->at(index.get_asnumber());
                                }
                                return Val1;
                        }
                default:
                        return Value();
        }
}
//////////////////////////////////////////////////////////////////////////////////////

String get_OperatorString(OperatorType c_operator)
{
        switch (c_operator)
        {
                case OP_EMPTY :         return "(0)EMPTY";
                case OPn_ADD :          return "(2)ADD";
                case OPn_MUL :          return "(2)MUL";
                case OPn_DIV :          return "(2)DIV";
                case OPn_SUB :          return "(2)SUB";
                case OPn_MOD :          return "(2)MOD";
                case OPn_POW :          return "(2)POW";
                case OPn_SIN :          return "(1)SIN";
                case OPn_COS :          return "(1)COS";
                case OPn_TAN :          return "(1)TAN";
                case OPn_ArcSIN :       return "(1)ArcSIN";
                case OPn_ArcCOS :       return "(1)ArcCOS";
                case OPn_ArcTAN :       return "(1)ArcTAN";
                case OPl_listGET :      return "(2)GET";
                case OPb_AND :          return "(2)AND";
                case OPb_OR  :          return "(2)OR";
                case OPb_NOT :          return "(1)NOT";
                case OPb_XOR :          return "(2)XOR";
                case OPb_COND :         return "(3)IF_ELSE";
                case OPc_strictINF :    return "(2)strictINF"; 
                case OPc_strictSUP :    return "(2)strictSUP"; 
                case OPc_equalINF :     return "(2)equalINF"; 
                case OPc_equalSUP :     return "(2)equalSUP"; 
                case OPc_EQUAL :        return "(2)EQUAL"; 
                case OPc_roundEQUAL :   return "(2)roundEQUAL"; 
                case OPc_UNEQUAL :      return "(2)UNEQUAL"; 
                case OPv_REF :          return "(1)REF";
                case OPl_listCREATE :       return "(1)LIST_CREATE";
                case OPl_listfillCREATE :   return "(2)LIST_CREATE_FILL";
                case OPl_listSTART :        return "(0)LIST_START";
                case OPl_listEND :          return "(N)LIST_END";
                case OPl_listSIZE :        return "(1)LIST_SIZE";
                case OPgk_RETURNED :    return "(0)RETVAL";
                case OPgk_VARCOUNT :    return "(0)VARCOUNT";

                case OPtemp_parenthesis_open :    return "'('";
                case OPtemp_parenthesis_close :    return "')'";
                default :               return (c_operator>=OP_COUNT)? "INVALID" : "Op index undef in 'get_OperatorString()'";
        }
} 

String get_value_color(ValueType vtype)
{
        switch (vtype)
        {
                case VALUE_UNDEF: return RED;
                case VALUE_NUMB: return CYAN;
                case VALUE_BOOL: return BLUE;
                case VALUE_LIST:
                case VALUE_STRING: return YELLOW;
                case VALUE_VAREFERENCE:
                case VALUE_VARIABLE: return GREEN;
                case VALUE_OPERATOR: return MAGENTA "Op_";
                default: 
                        if (vtype>=VALUE_VALTYPECOUNT) return RED "ERROR_INVALID_VALUETYPE_";
                        else return RED "UncoloredType_";
        }
}; //VALUE_UNDEF, VALUE_NUMB, VALUE_BOOL, VALUE_STRING, VALUE_VARIABLE, VALUE_OPERATOR, VALUE_VALTYPECOUNT

//overload to be display with cout
Value::operator String() const
{
        return string();
}
std::ostream& operator<<(std::ostream& out, const Value & thisval)
{
        out << get_value_color(thisval.val_type);

        //variable display
        if (thisval.val_type==VALUE_VARIABLE or thisval.val_type==VALUE_VAREFERENCE)
        {
                bool is_undefined = global_executer_acessor->get_var(thisval.val_variable).val_type == VALUE_UNDEF;
                if (thisval.val_type==VALUE_VARIABLE)
                        out << "var[" << thisval.val_variable;
                else if (thisval.val_type==VALUE_VAREFERENCE)
                        out << "ref[" << thisval.val_variable;

                //add the ending
                if (is_undefined)       out << "]";
                else                    out << "]=" << thisval.string() << "\033[0m" ;
        }
        else   
                out << thisval.string() << "\033[0m" ;
        
        return out;
}

Value Value::get_var_data() const
{
        //if its not a variable, lets not fucking care
        Value var_data = * this;
        un_variable(var_data);
        return var_data;
        //loop in case its a link to a variable, or something
        //if (vardata.val_type == VALUE_VARIABLE) ...
}//

void un_variable(Value & val)
{
        //if the value is a variable, get its non variable value
        //if its STILL a variable, continue
        while (val.val_type == VALUE_VARIABLE
                or val.val_type == VALUE_VAREFERENCE)
        {
                if (val.val_type == VALUE_VARIABLE)
                        val = global_executer_acessor->get_var(val.val_variable);

                if (val.val_type == VALUE_VAREFERENCE)
                        val = global_executer_acessor->get_var_abs(val.val_variable);
        }               
}

void un_variable_maintain_reference(Value & val)
{
        while (val.val_type == VALUE_VARIABLE)
        {
                val = global_executer_acessor->get_var(val.val_variable);
        }
}

Value variable_to_reference(Value val)
{        
        switch (val.val_type)
        {
                case VALUE_VARIABLE:
                        return Value(val.val_variable, true);
                case VALUE_NUMB: //get variable index numb
                        return Value((int)val.val_numb, false);

                case VALUE_VAREFERENCE: //don't change anything
                default:
                        return val;
        }
}

String value_array_to_string(const Array<Value> & array)
{
	if (array.empty()) return "{}";

	String printable = "{";
	for (Value element : array)
		printable += element.string() + ", ";

	//replace the last ", " with '}'
	printable.pop_back();
	printable[printable.length()-1] = '}';
	
	return printable;
}

String operator_array_to_string(const Array<OperatorType> & array)
{
	if (array.empty()) return "{}";

	String printable = "{";
	for (OperatorType element : array)
		printable += get_OperatorString(element) + ", ";

	//replace the last ", " with '}'
	printable.pop_back();
	printable[printable.length()-1] = '}';
	
	return printable;
}