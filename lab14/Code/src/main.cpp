#include <iostream>
#include <string>
#include <stack>
#include <queue>

using namespace std;

int main()
{
// Task1    
    string word = "aboa";

    stack<char> st;
    queue<char> qu;

    for(char symb : word) {
        st.push(symb);
        qu.push(symb);
    }

    bool isPoly = true;

    while(!st.empty() && !qu.empty()) {
        if(st.top() != qu.front()) { isPoly = false; break; }

        st.pop(); qu.pop();
    }

    cout << word << " is" << (isPoly ? "" : "n't") << " a polyndrome.\n";

    
// Task2
    string text = "({(}))";

    bool isBalanced = true;

    for(char sym : text){
        if (sym =='(' ||sym =='{'){
            st.push(sym);
        }else if(sym == ')'){
            if(st.empty() || st.top()!='('){
                isBalanced = false;
                break;
            }
            st.pop();
        }else if(sym == '}'){
            if(st.empty() || st.top()!='{'){
                isBalanced = false;
                break;
            }
            st.pop();
        }
    }

    if(!st.empty()) isBalanced = false;

    cout << text << " is" << (isBalanced ? "" : "n't") << " balanced.\n";

    return 0;
}
