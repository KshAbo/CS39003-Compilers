// Name: Kshetrimayum Abo
// Roll Number: 23CS30029
#include <bits/stdc++.h>
#include "lex.yy.c"

extern string token_value;
int64_t token;
map<string, string> symbol_table;

void LINE();
string EXPR();
string REST();
string ARG();
string XPNT();
string BASE();

void LINE(){

    string result; // The final string that is to be stored in the symbol table
    string name; // Variable name
    if(token == ID){
        name = token_value;
        token = yylex();
        if(token == ASG){
            token = yylex();
            if(token == STR || REF || LPN){
                result = EXPR();
                symbol_table[name] = result;
                cout << "+++ Storing " << name << " = " << symbol_table[name] << endl;
            }
            else{
                cout << "ERROR:: LINE: token != STR" << endl;
            }
        }else{
            cout << "ERROR:: LINE: token != ASG" << endl;
        }
    }else{
        cout << "ERROR:: LINE: token != ID" << endl;
    }
}

string EXPR(){
    string result;
    if(token == STR || token == REF || token == LPN){
        result = ARG();
        result += REST();
        return result;
    }else{
        cout << "ERROR:: EXPR: token = " << token << endl;
        return "";
    }
}

string REST(){
    string result;
    if(token == RPN){
        return "";
    }else if(token == EOL){
        return "";
    }
    else if(token == DOT){
        token = yylex();
        result = EXPR();
        return result;
    }else{
        cout << "ERROR:: REST: token = " << token << endl;
        return "";
    }
}

string ARG(){
    string result = "";
    string reference;
    if (token == STR || token == REF || token == LPN){
        reference = BASE();
        string value = XPNT();
        int64_t exponent = (value.length() != 0) ? stoi(value) : 1;
        
        //Exponentiation of string
        while(exponent--){
            result += reference;
        }

        return result;
    }else{
        cout << "ERROR:: ARG: token = " << token << endl;
        return "";
    }
}

string XPNT(){

    string result;
    if(token == RPN || token == DOT || token == EOL){
        return "";
    }else if(token == CRT){
        token = yylex();
        if(token == NUM){
            string ret = token_value;
            token = yylex();
            return ret;
        }else{
            cout << "ERROR:: XPNT: token = " << token << endl;
            return "";
        }
    }else{
        cout << "ERROR:: XPNT: token = " << token << endl;
        return "";
    }

}

string BASE(){
    if(token == STR){
        string ret = token_value;
        token = yylex();
        return ret;
    }else if(token == REF){
        token = yylex();
        return symbol_table[token_value];
    }else if(token == LPN){
        token = yylex();
        string result = EXPR();
        if(token == RPN) {token = yylex(); return result;}
        else return "";
    }else{
        cout << "ERROR:: BASE: token = " << token << endl;
        return "";
    }
}

int main(int argc, char const *argv[])
{
    while((token = yylex())){
        LINE();
    }
    return 0;
}
