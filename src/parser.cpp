/**
 * @file parser.cpp
 * @brief Parsing implementation for Scheme syntax tree to expression tree conversion
 * 
 * This file implements the parsing logic that converts syntax trees into
 * expression trees that can be evaluated.
 * primitive operations, and function applications.
 */

#include "RE.hpp"
#include "Def.hpp"
#include "syntax.hpp"
#include "value.hpp"
#include "expr.hpp"
#include <map>
#include <string>
#include <iostream>

#define mp make_pair
using std::string;
using std::vector;
using std::pair;

extern std::map<std::string, ExprType> primitives;
extern std::map<std::string, ExprType> reserved_words;

/**
 * @brief Default parse method (should be overridden by subclasses)
 */
Expr Syntax::parse(Assoc &env) {
    throw RuntimeError("Unimplemented parse method");
}

Expr Number::parse(Assoc &env) {
    return Expr(new Fixnum(n));
}

Expr RationalSyntax::parse(Assoc &env) {
    //TODO: complete the rational parser
    return Expr(new RationalNum(numerator, denominator));
}

Expr SymbolSyntax::parse(Assoc &env) {
    return Expr(new Var(s));
}

Expr StringSyntax::parse(Assoc &env) {
    return Expr(new StringExpr(s));
}

Expr TrueSyntax::parse(Assoc &env) {
    return Expr(new True());
}

Expr FalseSyntax::parse(Assoc &env) {
    return Expr(new False());
}

Expr List::parse(Assoc &env) {
    if (stxs.empty()) {
        return Expr(new Quote(Syntax(new List())));
    }

    //TODO: check if the first element is a symbol
    //If not, use Apply function to package to a closure;
    //If so, find whether it's a variable or a keyword;
    SymbolSyntax *id = dynamic_cast<SymbolSyntax*>(stxs[0].get());
    if (id == nullptr) {
        //TODO: TO COMPLETE THE LOGIC
    }else{
    string op = id->s;
    vector<Expr> parameters;
    // Parse parameters for all cases
    for (size_t i = 1; i < stxs.size(); i++) {
        parameters.push_back(stxs[i]->parse(env));
    }

    if (find(op, env).get() != nullptr) {
        //TODO: TO COMPLETE THE PARAMETER PARSER LOGIC
        // This is a variable that contains a procedure - apply it
        return Expr(new Apply(new Var(op), parameters));
    }
    if (primitives.count(op) != 0) {
        
        ExprType op_type = primitives[op];
        if (op_type == E_PLUS) {
            if (parameters.size() == 2) {
                return Expr(new Plus(parameters[0], parameters[1])); 
            } else {
                throw RuntimeError("Wrong number of arguments for +");
            }
        } else if (op_type == E_MINUS) {
            //TODO: TO COMPLETE THE LOGIC
            if (parameters.size() == 2) {
                return Expr(new Minus(parameters[0], parameters[1]));
            } else {
                throw RuntimeError("Wrong number of arguments for -");
            }
        } else if (op_type == E_MUL) {
            //TODO: TO COMPLETE THE LOGIC
            if (parameters.size() == 2) {
                return Expr(new Mult(parameters[0], parameters[1]));
            } else {
                throw RuntimeError("Wrong number of arguments for *");
            }
        }  else if (op_type == E_DIV) {
            //TODO: TO COMPLETE THE LOGIC
            if (parameters.size() == 2) {
                return Expr(new Div(parameters[0], parameters[1]));
            } else {
                throw RuntimeError("Wrong number of arguments for /");
            }
        } else if (op_type == E_MODULO) {
            if (parameters.size() != 2) {
                throw RuntimeError("Wrong number of arguments for modulo");
            }
            return Expr(new Modulo(parameters[0], parameters[1]));
        } else if (op_type == E_LIST) {
            return Expr(new ListFunc(parameters));
        } else if (op_type == E_LT) {
            //TODO: TO COMPLETE THE LOGIC
            if (parameters.size() == 2) {
                return Expr(new Less(parameters[0], parameters[1]));
            } else {
                throw RuntimeError("Wrong number of arguments for <");
            }
        } else if (op_type == E_LE) {
            //TODO: TO COMPLETE THE LOGIC
            if (parameters.size() == 2) {
                return Expr(new LessEq(parameters[0], parameters[1]));
            } else {
                throw RuntimeError("Wrong number of arguments for <=");
            }
        } else if (op_type == E_EQ) {
            //TODO: TO COMPLETE THE LOGIC
            if (parameters.size() == 2) {
                return Expr(new Equal(parameters[0], parameters[1]));
            } else {
                throw RuntimeError("Wrong number of arguments for =");
            }
        } else if (op_type == E_GE) {
            if (parameters.size() == 2) {
                return Expr(new GreaterEq(parameters[0], parameters[1]));
            } else {
                throw RuntimeError("Wrong number of arguments for >=");
            }
        } else if (op_type == E_GT) {
            if (parameters.size() == 2) {
                return Expr(new Greater(parameters[0], parameters[1]));
            } else {
                throw RuntimeError("Wrong number of arguments for >");
            }
        } else if (op_type == E_GE) {
            //TODO: TO COMPLETE THE LOGIC
        } else if (op_type == E_GT) {
            //TODO: TO COMPLETE THE LOGIC
        } else if (op_type == E_AND) {
            return Expr(new AndVar(parameters));
        } else if (op_type == E_OR) {
            return Expr(new OrVar(parameters));
        } else {
            //TODO: TO COMPLETE THE LOGIC
        }
    }

    if (reserved_words.count(op) != 0) {
    	switch (reserved_words[op]) {
			//TODO: TO COMPLETE THE reserve_words PARSER LOGIC
			case E_QUOTE:
				// Skip for now - requires conversion from Expr to Syntax
				throw RuntimeError("quote parsing not properly implemented yet");
			case E_IF:
				if (parameters.size() != 3) {
					throw RuntimeError("if requires exactly 3 arguments");
				}
				return Expr(new If(parameters[0], parameters[1], parameters[2]));
			case E_BEGIN:
				return Expr(new Begin(parameters));
			case E_COND:
				// Skip for now - requires converting from flat vector to vector of vectors
				throw RuntimeError("cond parsing not properly implemented yet");
			case E_LAMBDA:
				if (parameters.size() != 2) {
					throw RuntimeError("lambda requires exactly 2 arguments");
				}
				// Skip for now - requires converting first parameter to list of strings
				throw RuntimeError("lambda parsing not properly implemented yet");
			case E_DEFINE:
				if (parameters.size() != 2) {
					throw RuntimeError("define requires exactly 2 arguments");
				}
				// Skip for now - requires extracting variable name from first expression
				throw RuntimeError("define parsing not properly implemented yet");
			case E_LET:
				if (parameters.size() != 2) {
					throw RuntimeError("let requires exactly 2 arguments");
				}
				// Skip for now - requires converting first parameter to list of pairs
				throw RuntimeError("let parsing not properly implemented yet");
			case E_LETREC:
				if (parameters.size() != 2) {
					throw RuntimeError("letrec requires exactly 2 arguments");
				}
				// Skip for now - requires converting first parameter to list of pairs
				throw RuntimeError("letrec parsing not properly implemented yet");
			case E_SET:
				if (parameters.size() != 2) {
					throw RuntimeError("set! requires exactly 2 arguments");
				}
				// Skip for now - requires extracting variable name from first expression
				throw RuntimeError("set! parsing not properly implemented yet");
			case E_CONS:
				if (parameters.size() != 2) {
					throw RuntimeError("cons requires exactly 2 arguments");
				}
				return Expr(new Cons(parameters[0], parameters[1]));
			case E_CAR:
				if (parameters.size() != 1) {
					throw RuntimeError("car requires exactly 1 argument");
				}
				return Expr(new Car(parameters[0]));
			case E_CDR:
				if (parameters.size() != 1) {
					throw RuntimeError("cdr requires exactly 1 argument");
				}
				return Expr(new Cdr(parameters[0]));
			case E_SETCAR:
				if (parameters.size() != 2) {
					throw RuntimeError("set-car! requires exactly 2 arguments");
				}
				return Expr(new SetCar(parameters[0], parameters[1]));
			case E_SETCDR:
				if (parameters.size() != 2) {
					throw RuntimeError("set-cdr! requires exactly 2 arguments");
				}
				return Expr(new SetCdr(parameters[0], parameters[1]));
			case E_NOT:
				if (parameters.size() != 1) {
					throw RuntimeError("not requires exactly 1 argument");
				}
				return Expr(new Not(parameters[0]));
        	default:
            	throw RuntimeError("Unknown reserved word: " + op);
    	}
    }

    //default: use Apply to be an expression
    //TODO: TO COMPLETE THE PARSER LOGIC
}
}
