#include<bits/stdc++.h>
#include <cstring>
#include "lex.yy.c"
using namespace std;

union Value
{
    int number;
    char* string;
};

typedef struct ParserElement{
    uint32_t state;
    Value value;

    ParserElement(uint32_t s, char* v){
        state = s;
        value.string = v;
    }
    ParserElement(uint32_t s, int n){
        state = s;
        value.number = n;
    }
    ParserElement(uint32_t s){
        state = s;
        value.number = 0; // Default value, not used for specific semantic values
    }

} ParserElement;

map<pair<uint32_t, char>, uint32_t> GOTO;

void init(){
    GOTO[pair(0, 'L')] = 1;
    GOTO[pair(5, 'E')] = 4;
    GOTO[pair(5, 'A')] = 6;
    GOTO[pair(5, 'B')] = 15;
    GOTO[pair(6, 'R')] = 3;
    GOTO[pair(7, 'E')] = 13;
    GOTO[pair(7, 'A')] = 6;
    GOTO[pair(7, 'B')] = 15;
    GOTO[pair(10, 'E')] = 8;
    GOTO[pair(10, 'A')] = 6;
    GOTO[pair(10, 'B')] = 15;
    GOTO[pair(15, 'X')] = 14;
}

extern string token_value;
int64_t token;
map<string, string> symbol_table;
stack<ParserElement> parse_stack;

// The main parsing loop implementing the SLR(1) algorithm.
void parseLoop(){

    while(true){
        uint32_t s = parse_stack.top().state;
        int64_t a = token;
        
        // Rule: Accept on state 1 with EOL token.
        if ((s == 1) && (a == EOL)){
            cout << endl << "-> ACCEPT";
            return;
        }

        bool pass = false;

        // State 0: Shift on ID
        if(s == 0){
            if(a == ID){
                cout << "0 [s2] -> 2";
                char* symbol = strdup(token_value.c_str());
                ParserElement elem(2, symbol);
                parse_stack.push(elem);
                token = yylex();
                pass = true;
            }
        }
        // State 1: Accept state (handled at start of loop)
        else if(s == 1){
             pass = false;
        }
        // State 2: Shift on ASG (=)
        else if(s == 2){
            if(a == ASG){
                cout << " [s5] -> 5";
                ParserElement elem(5);
                parse_stack.push(elem);
                token = yylex();
                pass = true;
            }
        }
        // State 3: Reduce by rule 2 (E -> A R)
        else if(s == 3){
            if(a == RPN || a == EOL){
                ParserElement elemR = parse_stack.top(); parse_stack.pop();
                ParserElement elemA = parse_stack.top(); parse_stack.pop();
                uint32_t state = parse_stack.top().state;
                uint32_t new_state = GOTO[pair{state, 'E'}];
                cout << " [r2] <- " << state << " -> " << new_state << endl;

                size_t lenA = strlen(elemA.value.string);
                size_t lenR = strlen(elemR.value.string);
                char* new_string = (char*) malloc(lenA + lenR + 1);
                strcpy(new_string, elemA.value.string);
                strcat(new_string, elemR.value.string);
                
                free(elemA.value.string);
                free(elemR.value.string);

                ParserElement new_elem(new_state, new_string);
                parse_stack.push(new_elem);
                pass = true;
            }
        }
        // State 4: Reduce by rule 1 (L -> ID = E)
        else if(s == 4){
            if (a == EOL){
                ParserElement elemE = parse_stack.top(); parse_stack.pop();
                ParserElement elemASG = parse_stack.top(); parse_stack.pop();
                ParserElement elemID = parse_stack.top(); parse_stack.pop();
                uint32_t state = parse_stack.top().state;
                uint32_t new_state = GOTO[pair{state, 'L'}];
                cout << " [r1] <- " << state << " -> " << new_state;

                symbol_table[elemID.value.string] = elemE.value.string;
                cout << endl << "+++ Stored " << elemID.value.string << " = " << symbol_table[elemID.value.string];
                
                free(elemID.value.string);
                free(elemE.value.string);

                ParserElement new_elem(new_state);
                parse_stack.push(new_elem);
                pass = true;
            }
        }
        // State 5: Shift on STR, REF($ID), or LPN(()
        else if(s == 5){
            if(a == STR){
                cout << " [s11] -> 11";
                char* symbol = strdup(token_value.c_str());
                ParserElement elem(11, symbol);
                parse_stack.push(elem);
                token = yylex();
                pass = true;
            } else if(a == REF){
                cout << " [s12] -> 12";
                char* symbol;
                if(symbol_table.count(token_value) == 0){
                    cout << "\nError: Undefined variable $" << token_value << ". Using empty string." << endl;
                    symbol = strdup("");
                } else {
                    symbol = strdup(symbol_table[token_value].c_str());
                }
                ParserElement elem(12, symbol);
                parse_stack.push(elem);
                token = yylex();
                pass = true;
            } else if(a == LPN){
                cout << " [s10] -> 10";
                ParserElement elem(10);
                parse_stack.push(elem);
                token = yylex();
                pass = true;
            }
        }
        // State 6: Shift on CAT(+) or Reduce by rule 3 (R -> epsilon)
        else if(s == 6){
            if(a == CAT){
                cout << " [s7] -> 7";
                ParserElement elem(7);
                parse_stack.push(elem);
                token = yylex();
                pass = true;
            }
            else if(a == RPN || a == EOL){
                uint32_t state = parse_stack.top().state;
                uint32_t new_state = GOTO[pair{state, 'R'}];
                cout << " [r3] <- " << state << " -> " << new_state << endl;
                ParserElement new_elem(new_state, strdup(""));
                parse_stack.push(new_elem);
                pass = true;
            }
        }
        // State 7: Shift on STR, REF($ID), or LPN(()
        else if(s == 7){
            if(a == STR){
                cout << " [s11] -> 11";
                char* symbol = strdup(token_value.c_str());
                ParserElement elem(11, symbol);
                parse_stack.push(elem);
                token = yylex();
                pass = true;
            }
            else if(a == REF){
                cout << " [s12] -> 12";
                char* symbol;
                if(symbol_table.count(token_value) == 0){
                     cout << "\nError: Undefined variable $" << token_value << ". Using empty string." << endl;
                    symbol = strdup("");
                } else {
                    symbol = strdup(symbol_table[token_value].c_str());
                }
                ParserElement elem(12, symbol);
                parse_stack.push(elem);
                token = yylex();
                pass = true;
            } else if(a == LPN){
                cout << " [s10] -> 10";
                ParserElement elem(10);
                parse_stack.push(elem);
                token = yylex();
                pass = true;
            }
        }
        // State 8: Shift on RPN())
        else if(s == 8){
            if(a == RPN){
                cout << " [s9] -> 9";
                ParserElement elem(9);
                parse_stack.push(elem);
                token = yylex();
                pass = true;
            }
        }
        // State 9: Reduce by rule 10 (B -> ( E ))
        else if(s == 9){
            if(a == CAT || a == CRT || a == RPN || a == EOL){
                ParserElement elemRPN = parse_stack.top(); parse_stack.pop();
                ParserElement elemE = parse_stack.top(); parse_stack.pop();
                ParserElement elemLPN = parse_stack.top(); parse_stack.pop();
                uint32_t state = parse_stack.top().state;
                uint32_t new_state = GOTO[pair{state, 'B'}];
                cout << " [r10] <- " << state << " -> " << new_state << endl;
                
                char* symbol = strdup(elemE.value.string);
                free(elemE.value.string);
                
                ParserElement new_elem(new_state, symbol);
                parse_stack.push(new_elem);
                pass = true;
            }
        }
        // State 10: Shift on STR, REF, LPN. NO REDUCE ACTIONS.
        else if(s == 10){
            if(a == STR){
                cout << " [s11] -> 11";
                char* symbol = strdup(token_value.c_str());
                ParserElement elem(11, symbol);
                parse_stack.push(elem);
                token = yylex();
                pass = true;
            }
            else if(a == REF){
                cout << " [s12] -> 12";
                char* symbol;
                if(symbol_table.count(token_value) == 0){
                    cout << "\nError: Undefined variable $" << token_value << ". Using empty string." << endl;
                    symbol = strdup("");
                } else {
                    symbol = strdup(symbol_table[token_value].c_str());
                }
                ParserElement elem(12, symbol);
                parse_stack.push(elem);
                token = yylex();
                pass = true;
            } else if(a == LPN){
                cout << " [s10] -> 10";
                ParserElement elem(10);
                parse_stack.push(elem);
                token = yylex();
                pass = true;
            }
        }
        // State 11: Reduce by rule 8 (B -> STR)
        else if(s == 11){
            if(a == CAT || a == CRT || a == RPN || a == EOL){
                ParserElement elemSTR = parse_stack.top(); parse_stack.pop();
                uint32_t state = parse_stack.top().state;
                uint32_t new_state = GOTO[pair{state, 'B'}];
                cout << " [r8] <- " << state << " -> " << new_state << endl;
                
                char* symbol = strdup(elemSTR.value.string);
                free(elemSTR.value.string);
                
                ParserElement new_elem(new_state, symbol);
                parse_stack.push(new_elem);
                pass = true;
            }
        }
        // State 12: Reduce by rule 9 (B -> $ID)
        else if(s == 12){
            if(a == CAT || a == CRT || a == RPN || a == EOL){
                ParserElement elemREF = parse_stack.top(); parse_stack.pop();
                uint32_t state = parse_stack.top().state;
                uint32_t new_state = GOTO[pair{state, 'B'}];
                cout << " [r9] <- " << state << " -> " << new_state << endl;
                
                char* symbol = strdup(elemREF.value.string);
                free(elemREF.value.string);
                
                ParserElement new_elem(new_state, symbol);
                parse_stack.push(new_elem);
                pass = true;
            }
        }
        // State 13: Reduce by rule 4 (R -> + E)
        else if(s == 13){
            if(a == RPN || a == EOL){
                ParserElement elemE = parse_stack.top(); parse_stack.pop();
                ParserElement elemCAT = parse_stack.top(); parse_stack.pop();
                uint32_t state = parse_stack.top().state;
                uint32_t new_state = GOTO[pair{state, 'R'}];
                cout << " [r4] <- " << state << " -> " << new_state << endl;
                
                char* symbol = strdup(elemE.value.string);
                free(elemE.value.string);
                
                ParserElement new_elem(new_state, symbol);
                parse_stack.push(new_elem);
                pass = true;
            }
        }
        // State 14: Reduce by rule 5 (A -> B X)
        else if(s == 14){
            if(a == CAT || a == RPN || a == EOL){
                ParserElement elemX = parse_stack.top(); parse_stack.pop();
                ParserElement elemB = parse_stack.top(); parse_stack.pop();
                uint32_t state = parse_stack.top().state;
                uint32_t new_state = GOTO[pair{state, 'A'}];
                cout << " [r5] <- " << state << " -> " << new_state << endl;

                string result = "";
                int exponent = elemX.value.number;
                for(int i = 0; i < exponent; ++i) {
                    result += elemB.value.string;
                }
                
                free(elemB.value.string);

                char *symbol = strdup(result.c_str());
                ParserElement new_elem(new_state, symbol);
                parse_stack.push(new_elem);
                pass = true;
            }
        }
        // State 15: Shift on CRT(^) or Reduce by rule 6 (X -> epsilon)
        else if(s == 15){
            if(a == CAT || a == RPN || a == EOL){
                uint32_t state = parse_stack.top().state;
                uint32_t new_state = GOTO[pair{state, 'X'}];
                cout << " [r6] <- " << state << " -> " << new_state << endl;
                
                ParserElement new_elem(new_state, 1); // Epsilon exponent is 1
                parse_stack.push(new_elem);
                pass = true;
            } else if(a == CRT){
                cout << " [s16] -> 16";
                ParserElement elem(16);
                parse_stack.push(elem);
                token = yylex();
                pass = true;
            }
        }
        // State 16: Shift on NUM
        else if(s == 16){
            if(a == NUM){
                cout << " [s17] -> 17";
                int64_t exponent = (token_value.length() != 0) ? stoi(token_value) : 1;
                ParserElement elem(17, exponent);
                parse_stack.push(elem);
                token = yylex();
                pass = true;
            }
        }
        // State 17: Reduce by rule 7 (X -> ^ NUM)
        else if(s == 17){
            if(a == CAT || a == RPN || a == EOL){
                ParserElement elemNUM = parse_stack.top(); parse_stack.pop();
                ParserElement elemCRT = parse_stack.top(); parse_stack.pop();
                uint32_t state = parse_stack.top().state;
                uint32_t new_state = GOTO[pair{state, 'X'}];
                cout << " [r7] <- " << state << " -> " << new_state << endl;
                
                ParserElement new_elem(new_state, elemNUM.value.number);
                parse_stack.push(new_elem);
                pass = true;
            }
        }

        if(!pass){
            cout << "\nParse error in state " << s << " with token " << a << ". Exiting." << endl;
            exit(1); // Exit program on parse error as per specification
        }
    }
}

int main(int argc, char const *argv[])
{
    init();

    while(true){
        cout << "\n+++ Going to parse next statement";
        
        while(!parse_stack.empty()){
            parse_stack.pop();
        }
        
        cout << endl; // Start the trace on a new line

        ParserElement elem(0);
        parse_stack.push(elem);
        token = yylex();
        if (token == 0 || token == -1) { // Handle End of File
            break;
        }
        parseLoop();
    }

    return 0;
}
