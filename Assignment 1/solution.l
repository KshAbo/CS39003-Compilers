%{
    //Name: Kshetrimayum Abo
    //Roll Number: 23CS30029
    #include <bits/stdc++.h>
    using namespace std;

    map<string, string> symbol_table;
    string name = "";
    stack<string> st, ans;
    string temp = "";
    int lineno = 1;

%}

%x RVALUE
%x RANGE
%x ERROR

optws           [ \t]*
ws              [ \t]
alphabet_       [a-zA-Z_]
linvalid        [^a-zA-Z_]
rinvalid        [^a-zA-Z_0-9 \t\n$\[\]\.\^]
alphabet        [a-zA-Z]
numerical       [0-9]
alphanumeric    [a-zA-Z_0-9]
bracketopen     {optws}\[{optws}
qualifierrange  {optws}[<>]{optws}
bracketclose    {optws}\]{optws}
validname       {alphabet_}{alphanumeric}*
invalidname       [a-zA-Z_ ]
lookupname      \${optws}{alphabet_}{alphanumeric}*
newline         {optws}\n
comma           {optws},{optws}
equal           {optws}={optws}
operator        {optws}[.^]{optws}
operatordot     {optws}\.{optws}
operatorexpo    {optws}\^{optws}

%%


<INITIAL>{validname}{equal}    {
                                    string lexeme = yytext;
                                    auto it = lexeme.begin();
                                    while(*it != ' ' && *it != '\t' && *it != '=') it++;
                                    string var(lexeme.begin(), it);
                                    name = var;
                                    BEGIN RVALUE;
                                }

<INITIAL>{invalidname}          {
                                    cout << "\t*** Invalid lvalue: Line " << lineno << " cannot be processed" << endl;
                                    BEGIN ERROR;
                                }


<INITIAL>{linvalid}             {
                                    cout << "\t*** Invalid character '" << yytext << "' found. Line " << lineno << " cannot be processed" << endl;
                                    BEGIN ERROR;
                                }

<RVALUE>{rinvalid}              {
                                    cout << "\t*** Invalid character '" << yytext << "' found. Line " << lineno << " cannot be processed" << endl;
                                    BEGIN ERROR;
                                }

<RVALUE>{alphabet}+/{operator}  {
                                    temp = yytext;
                                }

<RVALUE>{operatordot}           {
                                    st.push(temp);
                                    // cout << "Processed dot: " << temp << endl;
                                    temp.clear();
                                }

<RVALUE>{operatorexpo}{numerical}+ {
                                    string lexeme = yytext;
                                    auto it = lexeme.begin();
                                    while(*it == ' ' || *it == '\t') it++;
                                    if(*it == '^') it++;
                                    while(*it == ' ' || *it == '\t') it++;
                                    string str_int = "";
                                    while(it != lexeme.end()){
                                        string c(1, *it);
                                        str_int.append(c);
                                        it++;
                                    }

                                    int exponent = stoi(str_int);
                                    string result = "";
                                    while(exponent--){
                                        result += temp;
                                    }
                                    temp = result;
                                    // cout << "Exponent: " << exponent << " String: " << str_int << endl;
                                    // cout << "Processed exponent: " << temp << endl;
                                }

<RVALUE>{numerical}            {
                                    cout << "\t*** Invalid character '" << yytext << "' found. Line " << lineno << " cannot be processed" << endl;
                                    BEGIN ERROR;
                                }

<RVALUE>{alphabet}+{bracketopen}           {
                                    string lexeme = yytext;
                                    string value = "";
                                    auto it = lexeme.begin();

                                    while(*it != ' ' && *it != '\t' && *it != '['){
                                        temp += *it;
                                        it++;
                                    }
                                    // cout << "String that will be used by bracket query: " << temp << endl;
                                    BEGIN RANGE;
                                }
<RVALUE>{bracketopen}           {
                                    // cout << "String that will be used by bracket query: " << temp << endl;
                                    if(temp.length() == 0){
                                        cout << "\t*** No string argument: Line " << lineno << " cannot be processed" << endl;
                                        BEGIN ERROR;
                                    }else{
                                        BEGIN RANGE;
                                    }
                                }

<RANGE>{qualifierrange}{numerical}     {
                                    string lexeme = yytext;
                                    // cout << "String to access: " << temp << endl;
                                    auto it = lexeme.begin();
                                    bool prefix = false;
                                    string str_int = "";
                                    while(*it == ' ' || *it == '\t') it++;
                                    if(*it == '<') {prefix = true; it++;}
                                    if(*it == '>') {prefix = false; it++;}
                                    while(*it == ' ' || *it == '\t') it++;
                                    while(it != lexeme.end()){
                                        string c(1, *it);
                                        str_int.append(c);
                                        it++;
                                    }
                                    int length = stoi(str_int);

                                    if(length < 0 || length >= temp.length()-1){
                                        cout << "\t*** Invalid length provided: " << length << " Line " << lineno << "cannot be processed" << endl;
                                        BEGIN ERROR;
                                    }
                                    if(prefix){
                                        temp = temp.substr(0, length);
                                    }
                                    else{
                                        temp = temp.substr(temp.length()-length, temp.length()-1);
                                    }
                                }
<RANGE>{qualifierrange}         {
                                    string lexeme = yytext;
                                    cout << "\t*** Invalid length provided in range: Line " << lineno << " cannot be processed" << endl;
                                    BEGIN ERROR;
                                }

<RANGE>{numerical}+{comma}{numerical}+             {
                                    string lexeme = yytext;
                                    // cout << "String to access: " << temp << endl;
                                    auto it = lexeme.begin();
                                    string str_int1 = "";
                                    while(*it != ','){
                                        string c(1, *it);
                                        str_int1.append(c);
                                        it++;
                                    }
                                    int range1 = stoi(str_int1);

                                    while(*it == ' ' || *it == '\t') it++;
                                    if(*it == ',') it++;
                                    while(*it == ' ' || *it == '\t') it++;

                                    string str_int2 = "";
                                    while(*it != ','){
                                        string c(1, *it);
                                        str_int2.append(c);
                                        it++;
                                    }
                                    int range2 = stoi(str_int2);

                                    if(range1 > range2 || range1 < 0 || range2 < 0 || range2 >= temp.length()-1){
                                        cout << "\t*** Invalid range provided: [" << range1 << ", " << range2 << "] Line " << lineno << " cannot be processed" << endl;
                                        BEGIN ERROR;
                                    }
                                    auto start = temp.begin() + range1;
                                    auto end = temp.begin() + range2 + 1;
                                    string new_temp(start, end);
                                    temp = new_temp;
                                }

<RANGE>{numerical}+             {
                                    string lexeme = yytext;
                                    // cout << "String to access: " << temp << endl;
                                    auto it = lexeme.begin();
                                    string str_int = "";
                                    while(*it != ','){
                                        string c(1, *it);
                                        str_int.append(c);
                                        it++;
                                    }
                                    int index = stoi(str_int);

                                    if(index < 0 || index >= temp.length()-1){
                                        cout << "\t*** Invalid index provided: " << index << endl;
                                        BEGIN ERROR;
                                    }
                                    string new_temp(1, temp[index]);
                                    temp = new_temp;
                                }


<RANGE>{bracketclose}           {
                                    BEGIN RVALUE;
                                }

<RVALUE>{alphabet}+/{newline}   {
                                    temp = yytext;
                                    st.push(temp);
                                    temp.clear();
                                }

<RVALUE>{optws}{lookupname}     {
                                    string lexeme = yytext;
                                    auto it = lexeme.begin();
                                    while(*it == ' ' || *it == '\t') it++;
                                    if(*it == '$') it++;
                                    while(*it == ' ' || *it == '\t') it++;
                                    string var(it, lexeme.end());
                                    if(symbol_table.count(var) == 0){
                                        cout << "\t*** Reference to undefined variable \"" << var << "\"" << endl;
                                        BEGIN ERROR;
                                    }
                                    temp = symbol_table[var];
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
                                    st.push(temp);
                                    while(!st.empty()){
                                        ans.push(st.top());
                                        st.pop();
                                    }
                                    string result = "";
                                    while(!ans.empty()){
                                        result += ans.top();
                                        ans.pop();
                                    }
                                    symbol_table[name] = result;
                                    // cout << "Processed r-value: " << symbol_table[name] << endl;
                                    cout << "+++ Line " << lineno << " processed: " << name << " is set to \"" << symbol_table[name] << "\"" << endl;

                                    temp.clear();
                                    lineno++;
                                    BEGIN INITIAL; 
                                }

<*>.                            { }
%%

int yywrap() {
    return 1;
}

int main(){
    yylex();
    return 0;
}
