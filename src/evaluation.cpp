/**
 * @file evaluation.cpp
 * @brief Expression evaluation implementation for the Scheme interpreter
 * @author luke36
 * 
 * This file implements evaluation methods for all expression types in the Scheme
 * interpreter. Functions are organized according to ExprType enumeration order
 * from Def.hpp for consistency and maintainability.
 */

#include "value.hpp"
#include "expr.hpp" 
#include "RE.hpp"
#include "syntax.hpp"
#include <cstring>
#include <vector>
#include <map>
#include <climits>

extern std::map<std::string, ExprType> primitives;
extern std::map<std::string, ExprType> reserved_words;

Value Fixnum::eval(Assoc &e) { // evaluation of a fixnum
    return IntegerV(n);
}

Value RationalNum::eval(Assoc &e) { // evaluation of a rational number
    return RationalV(numerator, denominator);
}

Value StringExpr::eval(Assoc &e) { // evaluation of a string
    return StringV(s);
}

Value True::eval(Assoc &e) { // evaluation of #t
    return BooleanV(true);
}

Value False::eval(Assoc &e) { // evaluation of #f
    return BooleanV(false);
}

Value MakeVoid::eval(Assoc &e) { // (void)
    return VoidV();
}

Value Exit::eval(Assoc &e) { // (exit)
    return TerminateV();
}

Value Unary::eval(Assoc &e) { // evaluation of single-operator primitive
    return evalRator(rand->eval(e));
}

Value Binary::eval(Assoc &e) { // evaluation of two-operators primitive
    return evalRator(rand1->eval(e), rand2->eval(e));
}

Value Variadic::eval(Assoc &e) { // evaluation of multi-operator primitive
    std::vector<Value> evaluated_args;
    for (auto &arg : rands) {
        evaluated_args.push_back(arg->eval(e));
    }
    return evalRator(evaluated_args);
}

Value Var::eval(Assoc &e) { // evaluation of variable
    // TODO: TO identify the invalid variable
    // We request all valid variable just need to be a symbol,you should promise:
    //The first character of a variable name cannot be a digit or any character from the set: {.@}
    //If a string can be recognized as a number, it will be prioritized as a number. For example: 1, -1, +123, .123, +124., 1e-3
    //Variable names can overlap with primitives and reserve_words
    //Variable names can contain any non-whitespace characters except #, ', ", `, but the first character cannot be a digit
    //When a variable is not defined in the current scope, your interpreter should output RuntimeError
    
    Value matched_value = find(x, e);
    if (matched_value.get() == nullptr) {
        if (primitives.count(x)) {
             static std::map<ExprType, std::pair<Expr, std::vector<std::string>>> primitive_map = {
                    {E_VOID,     {new MakeVoid(), {}}},
                    {E_EXIT,     {new Exit(), {}}},
                    {E_BOOLQ,    {new IsBoolean(new Var("parm")), {"parm"}}},
                    {E_INTQ,     {new IsFixnum(new Var("parm")), {"parm"}}},
                    {E_NULLQ,    {new IsNull(new Var("parm")), {"parm"}}},
                    {E_PAIRQ,    {new IsPair(new Var("parm")), {"parm"}}},
                    {E_PROCQ,    {new IsProcedure(new Var("parm")), {"parm"}}},
                    {E_SYMBOLQ,  {new IsSymbol(new Var("parm")), {"parm"}}},
                    {E_STRINGQ,  {new IsString(new Var("parm")), {"parm"}}},
                    {E_DISPLAY,  {new Display(new Var("parm")), {"parm"}}},
                    {E_PLUS,     {new PlusVar({}),  {}}},
                    {E_MINUS,    {new MinusVar({}), {}}},
                    {E_MUL,      {new MultVar({}),  {}}},
                    {E_DIV,      {new DivVar({}),   {}}},
                    {E_MODULO,   {new Modulo(new Var("parm1"), new Var("parm2")), {"parm1","parm2"}}},
                    {E_EXPT,     {new Expt(new Var("parm1"), new Var("parm2")), {"parm1","parm2"}}},
                    {E_EQQ,      {new EqualVar({}), {}}},
            };

            auto it = primitive_map.find(primitives[x]);
            //TOD0:to PASS THE parameters correctly;
            //COMPLETE THE CODE WITH THE HINT IN IF SENTENCE WITH CORRECT RETURN VALUE
            if (it != primitive_map.end()) {
                // For now, just return the primitive expression
                // This needs proper implementation with procedure values
                return it->second.first->eval(e);
            }
      }
    }
    return matched_value;
}

Value Plus::evalRator(const Value &rand1, const Value &rand2) { // +
    //TODO: To complete the addition logic
    if (rand1->v_type == V_INT && rand2->v_type == V_INT) {
        int a = dynamic_cast<Integer*>(rand1.get())->n;
        int b = dynamic_cast<Integer*>(rand2.get())->n;
        return IntegerV(a + b);
    }
    throw(RuntimeError("+ is only defined for integers"));
}

Value Minus::evalRator(const Value &rand1, const Value &rand2) { // -
    //TODO: To complete the substraction logic
    if (rand1->v_type == V_INT && rand2->v_type == V_INT) {
        int a = dynamic_cast<Integer*>(rand1.get())->n;
        int b = dynamic_cast<Integer*>(rand2.get())->n;
        return IntegerV(a - b);
    }
    throw(RuntimeError("- is only defined for integers"));
}

Value Mult::evalRator(const Value &rand1, const Value &rand2) { // *
    //TODO: To complete the Multiplication logic
    if (rand1->v_type == V_INT && rand2->v_type == V_INT) {
        int a = dynamic_cast<Integer*>(rand1.get())->n;
        int b = dynamic_cast<Integer*>(rand2.get())->n;
        return IntegerV(a * b);
    }
    throw(RuntimeError("* is only defined for integers"));
}

Value Div::evalRator(const Value &rand1, const Value &rand2) { // /
    //TODO: To complete the division logic
    if (rand1->v_type == V_INT && rand2->v_type == V_INT) {
        int a = dynamic_cast<Integer*>(rand1.get())->n;
        int b = dynamic_cast<Integer*>(rand2.get())->n;
        if (b == 0) {
            throw RuntimeError("Division by zero");
        }
        // For integer division, we might want to return a rational
        // For now, let's keep it simple with integer division
        return IntegerV(a / b);
    }
    throw RuntimeError("/ is only defined for integers");
    throw(RuntimeError("Wrong typename"));
}

Value Modulo::evalRator(const Value &rand1, const Value &rand2) { // modulo
    if (rand1->v_type == V_INT && rand2->v_type == V_INT) {
        int dividend = dynamic_cast<Integer*>(rand1.get())->n;
        int divisor = dynamic_cast<Integer*>(rand2.get())->n;
        if (divisor == 0) {
            throw(RuntimeError("Division by zero"));
        }
        return IntegerV(dividend % divisor);
    }
    throw(RuntimeError("modulo is only defined for integers"));
}

Value PlusVar::evalRator(const std::vector<Value> &args) { // + with multiple args
    if (args.empty()) {
        return IntegerV(0);
    }

    // Check if all arguments are integers or rationals
    bool all_int = true;
    for (const auto &arg : args) {
        if (arg->v_type != V_INT && arg->v_type != V_RATIONAL) {
            throw RuntimeError("+ is only defined for numbers");
        }
        if (arg->v_type == V_RATIONAL) {
            all_int = false;
        }
    }

    if (all_int) {
        // Integer addition
        int sum = 0;
        for (const auto &arg : args) {
            sum += dynamic_cast<Integer*>(arg.get())->n;
        }
        return IntegerV(sum);
    } else {
        // Mixed integer and rational addition
        // Convert everything to rational for calculation
        // This is a simplified implementation
        throw RuntimeError("Rational number addition not fully implemented");
    }
}

Value MinusVar::evalRator(const std::vector<Value> &args) { // - with multiple args
    if (args.empty()) {
        throw RuntimeError("- requires at least 1 argument");
    }

    // Check if all arguments are integers
    for (const auto &arg : args) {
        if (arg->v_type != V_INT) {
            throw RuntimeError("- is only defined for integers");
        }
    }

    if (args.size() == 1) {
        // Unary negation
        return IntegerV(-dynamic_cast<Integer*>(args[0].get())->n);
    } else {
        // Multiple argument subtraction
        int result = dynamic_cast<Integer*>(args[0].get())->n;
        for (size_t i = 1; i < args.size(); i++) {
            result -= dynamic_cast<Integer*>(args[i].get())->n;
        }
        return IntegerV(result);
    }
}

Value MultVar::evalRator(const std::vector<Value> &args) { // * with multiple args
    if (args.empty()) {
        return IntegerV(1);
    }

    // Check if all arguments are integers
    for (const auto &arg : args) {
        if (arg->v_type != V_INT) {
            throw RuntimeError("* is only defined for integers");
        }
    }

    int product = 1;
    for (const auto &arg : args) {
        product *= dynamic_cast<Integer*>(arg.get())->n;
    }
    return IntegerV(product);
}

Value DivVar::evalRator(const std::vector<Value> &args) { // / with multiple args
    if (args.empty()) {
        throw RuntimeError("/ requires at least 1 argument");
    }

    // Check if all arguments are integers
    for (const auto &arg : args) {
        if (arg->v_type != V_INT) {
            throw RuntimeError("/ is only defined for integers");
        }
    }

    if (args.size() == 1) {
        // Unary reciprocal
        int divisor = dynamic_cast<Integer*>(args[0].get())->n;
        if (divisor == 0) {
            throw RuntimeError("Division by zero");
        }
        return RationalV(1, divisor);
    } else {
        // Multiple argument division
        int result = dynamic_cast<Integer*>(args[0].get())->n;
        for (size_t i = 1; i < args.size(); i++) {
            int divisor = dynamic_cast<Integer*>(args[i].get())->n;
            if (divisor == 0) {
                throw RuntimeError("Division by zero");
            }
            result /= divisor;
        }
        return IntegerV(result);
    }
}

Value Expt::evalRator(const Value &rand1, const Value &rand2) { // expt
    if (rand1->v_type == V_INT && rand2->v_type == V_INT) {
        int base = dynamic_cast<Integer*>(rand1.get())->n;
        int exponent = dynamic_cast<Integer*>(rand2.get())->n;
        
        if (exponent < 0) {
            throw(RuntimeError("Negative exponent not supported for integers"));
        }
        if (base == 0 && exponent == 0) {
            throw(RuntimeError("0^0 is undefined"));
        }
        
        long long result = 1;
        long long b = base;
        int exp = exponent;
        
        while (exp > 0) {
            if (exp % 2 == 1) {
                result *= b;
                if (result > INT_MAX || result < INT_MIN) {
                    throw(RuntimeError("Integer overflow in expt"));
                }
            }
            b *= b;
            if (b > INT_MAX || b < INT_MIN) {
                if (exp > 1) {
                    throw(RuntimeError("Integer overflow in expt"));
                }
            }
            exp /= 2;
        }
        
        return IntegerV((int)result);
    }
    throw(RuntimeError("expt is only defined for integers"));
}

//A FUNCTION TO SIMPLIFY THE COMPARISON WITH INTEGER AND RATIONAL NUMBER
int compareNumericValues(const Value &v1, const Value &v2) {
    if (v1->v_type == V_INT && v2->v_type == V_INT) {
        int n1 = dynamic_cast<Integer*>(v1.get())->n;
        int n2 = dynamic_cast<Integer*>(v2.get())->n;
        return (n1 < n2) ? -1 : (n1 > n2) ? 1 : 0;
    }
    else if (v1->v_type == V_RATIONAL && v2->v_type == V_INT) {
        Rational* r1 = dynamic_cast<Rational*>(v1.get());
        int n2 = dynamic_cast<Integer*>(v2.get())->n;
        int left = r1->numerator;
        int right = n2 * r1->denominator;
        return (left < right) ? -1 : (left > right) ? 1 : 0;
    }
    else if (v1->v_type == V_INT && v2->v_type == V_RATIONAL) {
        int n1 = dynamic_cast<Integer*>(v1.get())->n;
        Rational* r2 = dynamic_cast<Rational*>(v2.get());
        int left = n1 * r2->denominator;
        int right = r2->numerator;
        return (left < right) ? -1 : (left > right) ? 1 : 0;
    }
    else if (v1->v_type == V_RATIONAL && v2->v_type == V_RATIONAL) {
        Rational* r1 = dynamic_cast<Rational*>(v1.get());
        Rational* r2 = dynamic_cast<Rational*>(v2.get());
        int left = r1->numerator * r2->denominator;
        int right = r2->numerator * r1->denominator;
        return (left < right) ? -1 : (left > right) ? 1 : 0;
    }
    throw RuntimeError("Wrong typename in numeric comparison");
}

Value Less::evalRator(const Value &rand1, const Value &rand2) { // <
    //TODO: To complete the less logic
    if (rand1->v_type == V_INT && rand2->v_type == V_INT) {
        int a = dynamic_cast<Integer*>(rand1.get())->n;
        int b = dynamic_cast<Integer*>(rand2.get())->n;
        return BooleanV(a < b);
    }
    throw RuntimeError("< is only defined for integers");
}

Value LessEq::evalRator(const Value &rand1, const Value &rand2) { // <=
    //TODO: To complete the lesseq logic
    if (rand1->v_type == V_INT && rand2->v_type == V_INT) {
        int a = dynamic_cast<Integer*>(rand1.get())->n;
        int b = dynamic_cast<Integer*>(rand2.get())->n;
        return BooleanV(a <= b);
    }
    throw RuntimeError("<= is only defined for integers");
}

Value Equal::evalRator(const Value &rand1, const Value &rand2) { // =
    //TODO: To complete the equal logic
    if (rand1->v_type == V_INT && rand2->v_type == V_INT) {
        int a = dynamic_cast<Integer*>(rand1.get())->n;
        int b = dynamic_cast<Integer*>(rand2.get())->n;
        return BooleanV(a == b);
    }
    throw RuntimeError("= is only defined for integers");
}

Value GreaterEq::evalRator(const Value &rand1, const Value &rand2) { // >=
    //TODO: To complete the greatereq logic
    if (rand1->v_type == V_INT && rand2->v_type == V_INT) {
        int a = dynamic_cast<Integer*>(rand1.get())->n;
        int b = dynamic_cast<Integer*>(rand2.get())->n;
        return BooleanV(a >= b);
    }
    throw RuntimeError(">= is only defined for integers");
}

Value Greater::evalRator(const Value &rand1, const Value &rand2) { // >
    //TODO: To complete the greater logic
    if (rand1->v_type == V_INT && rand2->v_type == V_INT) {
        int a = dynamic_cast<Integer*>(rand1.get())->n;
        int b = dynamic_cast<Integer*>(rand2.get())->n;
        return BooleanV(a > b);
    }
    throw RuntimeError("> is only defined for integers");
}

Value LessVar::evalRator(const std::vector<Value> &args) { // < with multiple args
    //TODO: To complete the less logic
    if (args.size() < 2) {
        throw RuntimeError("< requires at least 2 arguments");
    }

    // Check if all arguments are integers
    for (const auto &arg : args) {
        if (arg->v_type != V_INT) {
            throw RuntimeError("< is only defined for integers");
        }
    }

    // Check if the sequence is strictly increasing
    for (size_t i = 0; i < args.size() - 1; i++) {
        int val1 = dynamic_cast<Integer*>(args[i].get())->n;
        int val2 = dynamic_cast<Integer*>(args[i+1].get())->n;
        if (val1 >= val2) {
            return BooleanV(false);
        }
    }
    return BooleanV(true);
}

Value LessEqVar::evalRator(const std::vector<Value> &args) { // <= with multiple args
    //TODO: To complete the lesseq logic
    if (args.size() < 2) {
        throw RuntimeError("<= requires at least 2 arguments");
    }

    // Check if all arguments are integers
    for (const auto &arg : args) {
        if (arg->v_type != V_INT) {
            throw RuntimeError("<= is only defined for integers");
        }
    }

    // Check if the sequence is non-decreasing
    for (size_t i = 0; i < args.size() - 1; i++) {
        int val1 = dynamic_cast<Integer*>(args[i].get())->n;
        int val2 = dynamic_cast<Integer*>(args[i+1].get())->n;
        if (val1 > val2) {
            return BooleanV(false);
        }
    }
    return BooleanV(true);
}

Value EqualVar::evalRator(const std::vector<Value> &args) { // = with multiple args
    //TODO: To complete the equal logic
    if (args.size() < 2) {
        throw RuntimeError("= requires at least 2 arguments");
    }

    // Check if all arguments are integers
    for (const auto &arg : args) {
        if (arg->v_type != V_INT) {
            throw RuntimeError("= is only defined for integers");
        }
    }

    // Check if all values are equal
    int first_val = dynamic_cast<Integer*>(args[0].get())->n;
    for (size_t i = 1; i < args.size(); i++) {
        int val = dynamic_cast<Integer*>(args[i].get())->n;
        if (val != first_val) {
            return BooleanV(false);
        }
    }
    return BooleanV(true);
}

Value GreaterEqVar::evalRator(const std::vector<Value> &args) { // >= with multiple args
    //TODO: To complete the greatereq logic
    if (args.size() < 2) {
        throw RuntimeError(">= requires at least 2 arguments");
    }

    // Check if all arguments are integers
    for (const auto &arg : args) {
        if (arg->v_type != V_INT) {
            throw RuntimeError(">= is only defined for integers");
        }
    }

    // Check if the sequence is non-increasing
    for (size_t i = 0; i < args.size() - 1; i++) {
        int val1 = dynamic_cast<Integer*>(args[i].get())->n;
        int val2 = dynamic_cast<Integer*>(args[i+1].get())->n;
        if (val1 < val2) {
            return BooleanV(false);
        }
    }
    return BooleanV(true);
}

Value GreaterVar::evalRator(const std::vector<Value> &args) { // > with multiple args
    //TODO: To complete the greater logic
    if (args.size() < 2) {
        throw RuntimeError("> requires at least 2 arguments");
    }

    // Check if all arguments are integers
    for (const auto &arg : args) {
        if (arg->v_type != V_INT) {
            throw RuntimeError("> is only defined for integers");
        }
    }

    // Check if the sequence is strictly decreasing
    for (size_t i = 0; i < args.size() - 1; i++) {
        int val1 = dynamic_cast<Integer*>(args[i].get())->n;
        int val2 = dynamic_cast<Integer*>(args[i+1].get())->n;
        if (val1 <= val2) {
            return BooleanV(false);
        }
    }
    return BooleanV(true);
}

Value Cons::evalRator(const Value &rand1, const Value &rand2) { // cons
    //TODO: To complete the cons logic
    return PairV(rand1, rand2);
}

Value ListFunc::evalRator(const std::vector<Value> &args) {
    //TODO: To complete the list logic
    // Create a list by consing elements backwards
    Value result = NullV();
    for (auto it = args.rbegin(); it != args.rend(); ++it) {
        result = PairV(*it, result);
    }
    return result;
}

Value IsList::evalRator(const Value &rand) { // list?
    //TODO: To complete the list? logic
    // Check if it's a proper list (ends with null)
    Value current = rand;
    while (current->v_type == V_PAIR) {
        Pair* pair = dynamic_cast<Pair*>(current.get());
        current = pair->cdr;
    }
    return BooleanV(current->v_type == V_NULL);
}

Value Car::evalRator(const Value &rand) { // car
    //TODO: To complete the car logic
    if (rand->v_type != V_PAIR) {
        throw RuntimeError("car is only defined for pairs");
    }
    Pair* pair = dynamic_cast<Pair*>(rand.get());
    return pair->car;
}

Value Cdr::evalRator(const Value &rand) { // cdr
    //TODO: To complete the cdr logic
    if (rand->v_type != V_PAIR) {
        throw RuntimeError("cdr is only defined for pairs");
    }
    Pair* pair = dynamic_cast<Pair*>(rand.get());
    return pair->cdr;
}

Value SetCar::evalRator(const Value &rand1, const Value &rand2) { // set-car!
    //TODO: To complete the set-car! logic
    if (rand1->v_type != V_PAIR) {
        throw RuntimeError("set-car! is only defined for pairs");
    }
    Pair* pair = dynamic_cast<Pair*>(rand1.get());
    pair->car = rand2;
    return VoidV();
}

Value SetCdr::evalRator(const Value &rand1, const Value &rand2) { // set-cdr!
    //TODO: To complete the set-cdr! logic
    if (rand1->v_type != V_PAIR) {
        throw RuntimeError("set-cdr! is only defined for pairs");
    }
    Pair* pair = dynamic_cast<Pair*>(rand1.get());
    pair->cdr = rand2;
    return VoidV();
}

Value IsEq::evalRator(const Value &rand1, const Value &rand2) { // eq?
    // Check if type is Integer
    if (rand1->v_type == V_INT && rand2->v_type == V_INT) {
        return BooleanV((dynamic_cast<Integer*>(rand1.get())->n) == (dynamic_cast<Integer*>(rand2.get())->n));
    }
    // Check if type is Boolean
    else if (rand1->v_type == V_BOOL && rand2->v_type == V_BOOL) {
        return BooleanV((dynamic_cast<Boolean*>(rand1.get())->b) == (dynamic_cast<Boolean*>(rand2.get())->b));
    }
    // Check if type is Symbol
    else if (rand1->v_type == V_SYM && rand2->v_type == V_SYM) {
        return BooleanV((dynamic_cast<Symbol*>(rand1.get())->s) == (dynamic_cast<Symbol*>(rand2.get())->s));
    }
    // Check if type is Null or Void
    else if ((rand1->v_type == V_NULL && rand2->v_type == V_NULL) ||
             (rand1->v_type == V_VOID && rand2->v_type == V_VOID)) {
        return BooleanV(true);
    } else {
        return BooleanV(rand1.get() == rand2.get());
    }
}

Value IsBoolean::evalRator(const Value &rand) { // boolean?
    return BooleanV(rand->v_type == V_BOOL);
}

Value IsFixnum::evalRator(const Value &rand) { // number?
    return BooleanV(rand->v_type == V_INT);
}

Value IsNull::evalRator(const Value &rand) { // null?
    return BooleanV(rand->v_type == V_NULL);
}

Value IsPair::evalRator(const Value &rand) { // pair?
    return BooleanV(rand->v_type == V_PAIR);
}

Value IsProcedure::evalRator(const Value &rand) { // procedure?
    return BooleanV(rand->v_type == V_PROC);
}

Value IsSymbol::evalRator(const Value &rand) { // symbol?
    return BooleanV(rand->v_type == V_SYM);
}

Value IsString::evalRator(const Value &rand) { // string?
    return BooleanV(rand->v_type == V_STRING);
}

Value Begin::eval(Assoc &e) {
    //TODO: To complete the begin logic
    if (es.empty()) {
        return VoidV();
    }

    // Evaluate all expressions in order and return the last one
    Value last_result = IntegerV(0);  // Initialize with some value
    for (auto &expr : es) {
        last_result = expr->eval(e);
    }
    return last_result;
}

Value Quote::eval(Assoc& e) {
    // Quote just returns the expression as-is, without evaluating it
    // Note: This needs to be implemented with a Syntax parameter, not Value
    throw RuntimeError("Quote eval not properly implemented");
}

Value AndVar::eval(Assoc &e) { // and with short-circuit evaluation
    //TODO: To complete the and logic
    if (rands.empty()) {
        return BooleanV(true);  // Empty and returns #t
    }

    // Evaluate arguments left to right
    Value last_value = BooleanV(true);  // Initialize with some value
    for (auto &arg : rands) {
        last_value = arg->eval(e);
        // If any argument is #f, return #f immediately
        if (last_value->v_type == V_BOOL && !dynamic_cast<Boolean*>(last_value.get())->b) {
            return BooleanV(false);
        }
    }
    // Return the last value (not necessarily a boolean)
    return last_value;
}

Value OrVar::eval(Assoc &e) { // or with short-circuit evaluation
    //TODO: To complete the or logic
    if (rands.empty()) {
        return BooleanV(false);  // Empty or returns #f
    }

    // Evaluate arguments left to right
    for (auto &arg : rands) {
        Value val = arg->eval(e);
        // In Scheme, only #f is false, everything else is true
        if (val->v_type != V_BOOL || dynamic_cast<Boolean*>(val.get())->b) {
            return val;  // Return the first true value
        }
    }
    // All values were #f, return #f
    return BooleanV(false);
}

Value Not::evalRator(const Value &rand) { // not
    //TODO: To complete the not logic
    // In Scheme, only #f is false, everything else is true
    if (rand->v_type == V_BOOL) {
        Boolean* bool_val = dynamic_cast<Boolean*>(rand.get());
        return BooleanV(!bool_val->b);
    }
    // Any non-boolean value returns #f
    return BooleanV(false);
}

Value If::eval(Assoc &e) {
    //TODO: To complete the if logic
    Value condition_val = cond->eval(e);

    // In Scheme, only #f is false, everything else is true
    bool condition_result = true;
    if (condition_val->v_type == V_BOOL) {
        condition_result = dynamic_cast<Boolean*>(condition_val.get())->b;
    }

    if (condition_result) {
        return conseq->eval(e);
    } else {
        return alter->eval(e);
    }
}

Value Cond::eval(Assoc &env) {
    //TODO: To complete the cond logic
    throw RuntimeError("cond not implemented");
}

Value Lambda::eval(Assoc &env) {
    //TODO: To complete the lambda logic
    throw RuntimeError("lambda not implemented");
}

Value Apply::eval(Assoc &e) {
    if (rator->eval(e)->v_type != V_PROC) {throw RuntimeError("Attempt to apply a non-procedure");}
    throw RuntimeError("Apply not fully implemented yet");
    return VoidV();
}

Value Define::eval(Assoc &env) {
    throw RuntimeError("Define not implemented");
}

Value Let::eval(Assoc &env) {
    //TODO: To complete the let logic
    throw RuntimeError("Let not implemented");
}

Value Letrec::eval(Assoc &env) {
    //TODO: To complete the letrec logic
    throw RuntimeError("Letrec not implemented");
}

Value Set::eval(Assoc &env) {
    throw RuntimeError("Set not implemented");
}

Value Display::evalRator(const Value &rand) { // display function
    if (rand->v_type == V_STRING) {
        String* str_ptr = dynamic_cast<String*>(rand.get());
        std::cout << str_ptr->s;
    } else {
        rand->show(std::cout);
    }
    
    return VoidV();
}
