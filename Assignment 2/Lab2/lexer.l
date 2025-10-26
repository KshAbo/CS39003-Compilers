%{
    //Name: Kshetrimayum Abo
    //Roll Number: 23CS30029
    #include <bits/stdc++.h>
    using namespace std;

    #define ID  257
    #define NUM 258
    #define STR 259
    #define REF 260
    #define LPN 261
    #define RPN 262
    #define CRT 263
    #define DOT 264
    #define ASG 265
    #define EOL 266

    // map<string, string> symbol_table;
    string token_value;
    string name = "";
    stack<string> st, ans;
    string temp = "";
    int lineno = 1;

%}

%x RVALUE
%x ASSGN
%x EXPONENT
%x ERROR

optws           [ \t]*
ws              [ \t]
alphabet_       [a-zA-Z_]
linvalid        [^a-zA-Z_]
rinvalid        [^a-zA-Z_0-9 \t\n$\[\]\.\^]
alphabet        [a-zA-Z]
numerical       [0-9]
alphanumeric    [a-zA-Z_0-9]
bracketopen     {optws}\({optws}
bracketclose    {optws}\){optws}
validname       {alphabet_}{alphanumeric}*
invalidname     [a-zA-Z_ ]
lookupname      \${optws}{alphabet_}{alphanumeric}*
newline         {optws}\n
comma           {optws},{optws}
equal           {optws}={optws}
operator        {optws}[.^]{optws}
operatordot     {optws}\.{optws}
operatorexpo    {optws}\^{optws}

%%


<INITIAL>{validname}/{equal}    {
                                    string lexeme = yytext;
                                    auto it = lexeme.begin();
                                    while(*it != ' ' && *it != '\t' && it != lexeme.end()) it++;
                                    string var(lexeme.begin(), it);
                                    name = var;
                                    token_value = name;
                                    BEGIN ASSGN;
                                    return ID;
                                }

<ASSGN>{equal}                  { 
                                    BEGIN RVALUE;
                                    return ASG; 
                                }

<INITIAL>{invalidname}          {
                                    cout << "\t*** Invalid lvalue: Line " << lineno << " cannot be processed" << endl;
                                    BEGIN ERROR;
                                }


<INITIAL>{linvalid}             {
                                    cout << "\t*** Invalid character '" << yytext << "' found. Line " << lineno << " cannot be processed" << endl;
                                    BEGIN ERROR;
                                }

<RVALUE>{bracketopen}           {
                                    return LPN;
                                }

<RVALUE>{bracketclose}          {
                                    return RPN;
                                }

<RVALUE>{alphabet}+/{operator}  {
                                    temp = yytext;
                                    token_value = temp;
                                    return STR;
                                }

<RVALUE>{alphabet}+/{bracketclose}  {
                                    temp = yytext;
                                    token_value = temp;
                                    return STR;
                                }

<RVALUE>{alphabet}+/{newline}   {
                                    temp = yytext;
                                    st.push(temp);
                                    token_value = temp;
                                    temp.clear();
                                    return STR;
                                }

<RVALUE>{operatordot}           {
                                    st.push(temp);
                                    // cout << "Processed dot: " << temp << endl;
                                    temp.clear();
                                    return DOT;
                                }

<RVALUE>{operatorexpo}/{numerical}+ {
                                    string lexeme = yytext;
                                    auto it = lexeme.begin();
                                    while(*it == ' ' || *it == '\t') it++;
                                    if(*it == '^') it++;
                                    while(*it == ' ' || *it == '\t') it++;
                                    BEGIN EXPONENT;
                                    return CRT;
                                }

<EXPONENT>{numerical}+          {
                                    string str_int = "";
                                    string lexeme = yytext;
                                    auto it = lexeme.begin();
                                    while(it != lexeme.end()){
                                        string c(1, *it);
                                        str_int.append(c);
                                        it++;
                                    }
                                    token_value = str_int;
                                    BEGIN RVALUE;
                                    return NUM;
                                }

<RVALUE>{numerical}            {
                                    cout << "\t*** Invalid character '" << yytext << "' found. Line " << lineno << " cannot be processed" << endl;
                                    BEGIN ERROR;
                                }


<RVALUE>{optws}{lookupname}     {
                                    string lexeme = yytext;
                                    auto it = lexeme.begin();
                                    while(*it == ' ' || *it == '\t') it++;
                                    if(*it == '$') it++;
                                    while(*it == ' ' || *it == '\t') it++;
                                    string var(it, lexeme.end());
                                    // if(symbol_table.count(var) == 0){
                                    //     cout << "\t*** Reference to undefined variable \"" << var << "\"" << endl;
                                    //     BEGIN ERROR;
                                    // }
                                    // temp = symbol_table[var];
                                    token_value = var;
                                    return REF;
                                }

<ERROR>.*\n                     {
                                    lineno++;
                                    while(!st.empty()){
                                        ans.push(st.top());
                                        st.pop();
                                    }
                                    temp.clear();
                                    BEGIN INITIAL; 
                                }

<*>{newline}                    { 
                                    // st.push(temp);
                                    // while(!st.empty()){
                                    //     ans.push(st.top());
                                    //     st.pop();
                                    // }
                                    // string result = "";
                                    // while(!ans.empty()){
                                    //     result += ans.top();
                                    //     ans.pop();
                                    // }
                                    // symbol_table[name] = result;
                                    // cout << "Processed r-value: " << symbol_table[name] << endl;
                                    // cout << "+++ Line " << lineno << " processed: " << name << " is set to \"" << symbol_table[name] << "\"" << endl;

                                    // temp.clear();
                                    // lineno++;
                                    BEGIN INITIAL; 
                                    return EOL;
                                }

<*>.                            { }
%%

int yywrap() {
    return 1;
}
