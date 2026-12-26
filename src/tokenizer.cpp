#include <cctype>
#include <fstream>
#include <iostream>
#include <iterator>
#include <string>
#include <vector>
#include <unordered_set>
using namespace std;

vector<string> tokenize(const string& s) {
    vector<string> t;
    size_t i = 0, n = s.size();
    while (i < n) {
        unsigned char c = s[i];
        size_t start = i;
        if (isspace(c)) { i++; continue; }
        if (s.compare(i, 2, "//") == 0 || c == '#') {   // line comment, #include
            while (i < n && s[i] != '\n') i++;
            continue;
        }
        if (s.compare(i, 2, "/*") == 0) {               // block comment
            size_t end = s.find("*/", i + 2);
            i = (end == string::npos) ? n : end + 2;
            continue;
        }
        if (isalpha(c) || c == '_') {                   // word
            while (i < n && (isalnum((unsigned char)s[i]) || s[i] == '_')) i++;
        } else if (isdigit(c)) {                        // number
            while (i < n && (isalnum((unsigned char)s[i]) || s[i] == '.')) i++;
        } else if (c == '"' || c == '\'') {             // string or char
            i++;
            while (i < n && s[i] != c) i += (s[i] == '\\') ? 2 : 1;
            i++;
        } else {                                        // operator
            string two = s.substr(i, 2);
            bool pair = false;
            for (const char* op : {"++","--","+=","-=","*=","/=","==","!=","<=",">=","&&","||","<<",">>","->","::"})
                if (two == op) pair = true;
            i += pair ? 2 : 1;
        }
        t.push_back(s.substr(start, i - start));
    }
    return t;
}

vector<string> normalize(const vector<string>& tokens) {
    static const unordered_set<string> keep = {
        "auto","bool","break","case","catch","char","class","const","continue",
        "default","delete","do","double","else","enum","false","float","for",
        "if","int","long","namespace","new","private","protected","public",
        "return","short","signed","sizeof","static","struct","switch","template",
        "this","throw","true","try","typedef","unsigned","using","virtual",
        "void","while",
        "main","std","cin","cout","endl","printf","scanf","string","vector"
    };
    vector<string> out;
    for (const string& t : tokens) {
        unsigned char c = t[0];
        if (isdigit(c)) out.push_back("NUM");
        else if (c == '"') out.push_back("STR");
        else if (c == '\'') out.push_back("CHR");
        else if ((isalpha(c) || c == '_') && !keep.count(t)) out.push_back("ID");
        else out.push_back(t);
    }
    return out;
}

int main(int argc, char* argv[]) {
    if (argc < 2) { cerr << "Usage: tokenizer <file>\n"; return 1; }
    ifstream in(argv[1]);
    if (!in) { cerr << "Cannot open file\n"; return 1; }
    string code((istreambuf_iterator<char>(in)), istreambuf_iterator<char>());
    for (const string& tok : normalize(tokenize(code))) cout << tok << '\n';
}