// Name: Kshetrimayum Abo
// Roll Number: 23CS30029


#include <bits/stdc++.h>
using namespace std;

set<char> ACCEPTED_CHARS;
set<char> NUMBER_CHARS;
set<char> OPERATORS;
map<string, string> variables;
string VALID = "_abcdefghijklmnopqrstuvwxyzABCDEFGHIJKLMNOPQRSTUVWXYZ0123456789^.";

void init() {
    for(int64_t i = 97; i < 123; i++){
        ACCEPTED_CHARS.insert(i);
    }
    for(int64_t i = 65; i < 91; i++){
        ACCEPTED_CHARS.insert(i);
    }
    for(int64_t i = 48; i < 58; i++){
        ACCEPTED_CHARS.insert(i);
    }
    ACCEPTED_CHARS.insert('_');

    for(int64_t i = 48; i < 58; i++){
        NUMBER_CHARS.insert(i);
    }

    OPERATORS.insert('^');
    OPERATORS.insert('.');
}

void trimBlankSpace(string &str) {
    auto it = str.begin();
    while (it != str.end()) {
        if (*it == ' ')
        {
            str.erase(it);
            continue;
        }
        it++;
    }
}

void processRValue(string &str) {

    string input = str;

    stack<string> st;

    string temp;

    auto it = str.begin();
    while(it != str.end()) {

        // if alphabet, extend temp
        if(ACCEPTED_CHARS.count(*it)){
            string c(1, *it);
            temp.append(c);
            it++;
        }
        if(OPERATORS.count(*it)){

            if(*it == '.'){
                st.push(temp);
                temp.clear();
                st.push(".");
                it++;
                continue;
            }

            if(*it == '^'){
                st.push(temp);
                temp.clear();
                int64_t exponent = 0;

                //parse exponent value
                int64_t digits = 0, value = 0;
                stack<char> numeric;
                it++;
                
                while(NUMBER_CHARS.count(*it)){
                    numeric.push(*it);
                    digits++;
                    it++;
                }
                int i = 1;
                while(!numeric.empty()){
                    value = i*(numeric.top() - 48);
                    i *= 10;
                    numeric.pop();
                }

                string repeat = "";
                for(int i = 0; i < value; i++){
                    repeat += st.top();
                }
                st.pop();
                st.push(repeat);
            }

        }

        if(*it == '$'){
            it++;
            string name = "";
            while((*it != '.') && (*it != '^') && (it != str.end())){
                string c(1, *it);
                name.append(c);
                it++;
            }
            if(variables.count(name)){
                temp = variables[name];
            }else{
                cout << "*** Undefined varialble " << '"' << name << '"' << endl;
            }
        }

    }
    st.push(temp);

    stack<string> ans;
    while(!st.empty()){
        if(st.top() == "."){
            st.pop();
            continue;
        }
        ans.push(st.top());
        st.pop();
    }

    str.clear();
    while(!ans.empty()){
        str = str + ans.top();
        ans.pop();
    }

}

bool validityLValue(string& str){
    if(str == ""){
        cout << "l-value is empty!" << endl;
        return false;
    }
    if(NUMBER_CHARS.count(str[0])){
        cout << "l-value shouldn't begin with a number" << endl;
        return false;
    }
    return true;
}


int main()
{

    init();

    while (true)
    {
        string in;

        cout << "line> ";
        getline(cin, in);

        trimBlankSpace(in);

        if(in == "exit"){
            return 0;
        }


        // l-value = r-value
        // handle l-value, handle =, handle r-value

        int64_t pos_of_equal = in.find("=");
        if(pos_of_equal == -1){
            cout << "Invalid syntax, not of the form 'l-value = r-value'" << endl;
            continue;
        }

        string l_value = in.substr(0, pos_of_equal);
        string r_value = in.substr(pos_of_equal + 1, in.size());

        if(!validityLValue(l_value)){
            continue;
        }
        processRValue(r_value);

        cout << l_value << " is set to " << '"' <<  r_value << '"' << endl;
        variables[l_value] = r_value;

    }
}
