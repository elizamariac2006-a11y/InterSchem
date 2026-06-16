#include <SFML/Graphics.hpp>
#include <vector>
#include <string>
#include <iostream>
#include <algorithm>
#include <optional>
#include <cmath>
#include <memory>
#include <sstream>
#include <map>
#include <fstream>
#include <limits>
#include <stack>
#include <cstring>
#include <climits>

using namespace std;

string trim(const string& str) {
    size_t first = str.find_first_not_of(' ');
    if (string::npos == first) 
        return str;
    size_t last = str.find_last_not_of(' ');
    return str.substr(first, (last - first + 1));
}

string toUppercase(string str) {
    if (str.empty()) 
        return "";
    transform(str.begin(), str.end(), str.begin(), ::toupper);
    return str;
}

#define infinit INT_MAX
#define pi 3.1415926
#define epsi 0.0001f

enum blockTypes {
    START, 
    STOP, 
    READ, 
    PRINT, 
    ATRIBUIRE, 
    DECIZIE 
};

struct block {
    int id; 
    blockTypes blockType; 
    string expresie; 
    char variabila; 
    bool valuareBlock;
    block* next; 
    block* trueNext; 
    block* falseNext; 
    bool vizitat;
    block() : id(0), blockType(START), variabila(' '), valuareBlock(false), next(nullptr), trueNext(nullptr), falseNext(nullptr), vizitat(false) {}
};

struct schema { 
    block* startSchema; 
    block* endSchema; 
} sch;

float valoriVariabile[30]; 
bool amGasitEroare = false; 
int lastIdCreated = 0;

// Math
bool egale(float x, float y) {
    return x == y; 
}

bool diferite(float x, float y) {
    return x != y; 
}

float suma(float x, float y) { 
    if (diferite(x, infinit) && diferite(y, infinit)) 
        return (x + y); 
    return infinit; 
}

float diferenta(float x, float y) { 
    if (diferite(x, infinit) && diferite(y, infinit)) 
        return (x - y); 
    return infinit; 
}

float multiply(float x, float y) {
    if (fabs(x) < epsi || fabs(y) < epsi) 
        return 0; 
    if (diferite(infinit, x) && diferite(infinit, y)) 
        return x * y; 
    return infinit; 
}

float divide(float x, float y) { 
    if (fabs(x) < epsi)
        return 0; 
    if (fabs(y) > epsi) 
        return x / y; 
    return infinit; 
}

float power(float x, float y) { 
    if (x == 0 && y == 0) {
        amGasitEroare = true; 
        return infinit; 
    } 
    if (x < epsi) 
        return 0; 
    if (y < epsi) 
        return 1; 
    if (x == infinit || y == infinit) 
        return infinit; 
    return pow(x, y); 
}

float xmoduloy(float x, float y) { 
    if (y == 0) 
        return infinit; 
    if (x == 0) 
        return 0; 
    return fmod(x, y);
}

bool largerEqual(float x, float y) { 
    return (x >= y); 
}

bool larger(float x, float y) { 
    return (x > y); 
}

bool smallerEqual(float x, float y) { 
    return (x <= y); 
}

bool smaller(float x, float y) { 
    return (x < y); 
}

float sinus(float x) { 
    if (diferite(infinit, x))
        return sin(x); 
    return infinit; 
}

float cosinus(float x) { 
    if (diferite(infinit, x)) 
        return cos(x); 
    return infinit; 
}

float modul(float x) { 
    if (diferite(x, infinit)) 
        return fabs(x); 
    return infinit; 
}

float radical(float x) { 
    if (x < 0) { 
        amGasitEroare = true; 
        return 0.f; 
    } 
    if (diferite(x, infinit)) 
        return sqrt(x); 
    return infinit; 
}

float logaritm(float x) { 
    if (larger(x, epsi) && diferite(x, infinit))
        return log(x); 
    return infinit; 
}

bool esteFunctie(char ch) { 
    return (strchr("lrcsa", ch) != 0); 
}

int prioritateOperatori(char op) {
    if (op == '(') return -1;
    if (op == '=' || op == '#' || op == '<' || op == '>' || op == '!' || op == '$') return 0;
    if (op == '+' || op == '-') return 1;
    if (op == '*' || op == '/' || op == '%') return 2;
    if (op == '^') return 3;
    if (esteFunctie(op)) return 4;
    return -1;
}
bool esteCaracter(char ch) { 
    return (ch >= 'a' && ch <= 'z'); 
}

bool esteOperator(char op) {
    return (strchr("+-*/=<>#%^", op) != 0);
}

bool esteCifra(char cif) { 
    return (strchr("0123456789", cif) != 0); 
}

bool esteCaracterNepermis(char c) { 
    if (strchr(",@$&~|;:'?`_", c) != 0) 
        return true; 
    if (c >= 'A' && c <= 'Z') 
        return true; 
    return false; 
}

bool esteCorectParantezat(string sir) {
    stack<char> st; int len = sir.size();
    for (int i = 0; i < len; i++) {
        if (sir[i] == '(') 
            st.push(sir[i]);
        else if (sir[i] == ')') { 
            if (st.empty()) 
                return false; 
            st.pop(); 
        }
    }
    return st.empty();
}

void citirePentruBlock(string sir) {
    if (cin.fail()) { 
        cin.clear(); 
    }

    int index, len; 
    len = sir.size(); 
    index = 0;
    while (index < len && (sir[index] < 'a' || sir[index] > 'z')) {
        if (sir[index] != ' ') { 
            cout << "citire incorecta!!!!\n"; 
            amGasitEroare = true; return; 
        }
        index++;
    }
    if (index == len) {
        cout << "citire lipsa!!!!\n";
        amGasitEroare = true; 
        return; 
    }
    string aux(sir); 
    if (aux.size() < index + 7) { 
        amGasitEroare = true; 
        cout << "citire incorecta!!!!\n"; 
        return; 
    }
    aux = aux.substr(index, 7); 
    if (aux != "citeste") { 
        cout << "citire incorecta!!!!\n"; 
        amGasitEroare = true; return; 
    }

    for (int i = index + 7; i < len; ) {
        if (sir[i] == ' ' || sir[i] == ',') i++;
        else if (sir[i] >= 'a' && sir[i] <= 'z') {
            if (i + 1 < len && (sir[i + 1] >= 'a' && sir[i + 1] <= 'z')) { 
                cout << "variabile incorecte!!!!\n"; 
                amGasitEroare = true; 
                return; 
            } else {
                cout << "\n[CONSOLA] Introduceti valoare pentru '" << sir[i] << "': ";
                float valoareCitita;
                if (!(cin >> valoareCitita)) {
                    amGasitEroare = true; 
                    cout << "Eroare input! (Verifica consola)\n";
                    cin.clear(); 
                    cin.ignore(10000, '\n'); 
                    return;
                }
                valoriVariabile[(int)(sir[i] - 'a')] = valoareCitita; i++;
            }
        }
        else { 
            cout << "citire incorecta!!!!\n"; 
            amGasitEroare = true; 
            return;
        }
    }
}

void afisarePentruBlock(string sir) {
    int index, len; 
    bool amGasitVariabila = false; 
    index = 0; 
    len = sir.size();
    while (index < len && (sir[index] < 'a' || sir[index] > 'z')) {
        if (sir[index] != ' ') { 
            cout << "afisare incorecta!!!!\n";
            amGasitEroare = true; 
            return; 
        } 
        index++; 
    }

    if (index == len) { 
        cout << "afisare lipsa!!!!\n"; 
        amGasitEroare = true; 
        return; 
    }

    string aux(sir); 
    if (aux.size() < index + 5) {
        amGasitEroare = true; 
        cout << "afisare incorecta!!!!\n"; 
        return; 
    }

    aux = aux.substr(index, 5); 
    if (aux != "scrie") { 
        cout << "afisare incorecta!!!!\n"; 
        amGasitEroare = true;
        return; 
    }

    for (int i = index + 5; i < len; ) {
        if (sir[i] == ' ' || sir[i] == ',')
            i++;
        else if (sir[i] >= 'a' && sir[i] <= 'z') {
            if (i + 1 < len && (sir[i + 1] >= 'a' && sir[i + 1] <= 'z')) {
                cout << "variabile invalide!!!!\n"; 
                amGasitEroare = true;
                return; 
            } else { 
                cout << sir[i] << " = " << valoriVariabile[(int)(sir[i] - 'a')] << "\n"; 
                i++; 
                amGasitVariabila = true;
            }
        }
        else {
            if (esteCifra(sir[i])) {
                string numarDeAfiat = "";
                while (i < len && (esteCifra(sir[i]) || sir[i] == '.')) { 
                    numarDeAfiat += sir[i]; 
                    i++; 
                }
                cout << numarDeAfiat << " ";
                amGasitVariabila = true;
            } else if (sir[i] == '"') {
                i++;
                while (i < len && sir[i] != '"') {
                    cout << sir[i];
                    i++; 
                }
                i++;
                amGasitVariabila = true;
            } else { cout << "scriere incorecta!!!!\n"; amGasitEroare = true; return; }
        } 
    }
    if (!amGasitVariabila) { cout << "nu ati afisat nimic!!!!\n"; amGasitEroare = true; return; }
}

string eliminaSpatiile(string sir) {
    string sirNou = ""; 
    int len = sir.size();
    for (int i = 0; i < len; i++) 
        if (sir[i] != ' ') 
            sirNou += sir[i];
    return sirNou;
}

bool expresiaEsteScrisaCorect(string sir, block* b) {
    if (!esteCorectParantezat(sir)) { 
        amGasitEroare = true; 
        cout << "parantezare gresita la blocul " << b->id << "!!!!\n";
        return false; 
    }
    sir = eliminaSpatiile(sir); 
    int len = sir.size();
    for (int i = 0; i < len; i++) {
        if (esteCaracterNepermis(sir[i])) 
            return false;
        if (esteCaracter(sir[i])) {
            if (esteFunctie(sir[i]) && (i + 1 < len) && sir[i + 1] == '(') 
                continue;
            if ((i + 1 < len) && sir[i + 1] != ')' && !esteOperator(sir[i + 1])) 
                return false;
        }
        if (sir[i] == '.') { 
            if (i == 0 || i == len - 1)
                return false; 
            if (!esteCifra(sir[i - 1]) || !esteCifra(sir[i + 1])) 
                return false; 
        }
        if (sir[i] == '=') {
            if (i + 1 < len && sir[i + 1] == '=') { 
                i++; 
                continue; 
            } 
        }
        if (sir[i] == '!') { 
            if (i + 1 < len && sir[i + 1] == '=') { 
                i++; 
                continue; 
            }  else  return false; 
        }
        if (sir[i] == '<') { 
            if (i + 1 < len && sir[i + 1] == '=') { 
                i++; 
                continue; 
            } 
        }
        if (sir[i] == '>') {
            if (i + 1 < len && sir[i + 1] == '=') {
                i++; 
                continue; 
            } 
        }
        if (esteOperator(sir[i]) && sir[i] != '=' && i + 1 < len && esteOperator(sir[i + 1])) 
            return false;
        if (sir[i] == '(') {
            if (i > 0 && !esteOperator(sir[i - 1]) && !esteFunctie(sir[i - 1]) && (sir[i - 1] != '('))
                return false;
            if (sir[i + 1] != '+' && sir[i + 1] != '-' && sir[i + 1] != '(' && !esteCaracter(sir[i + 1]) && !esteCifra(sir[i + 1])) 
                return false;
        }
    }
    return true;
}

float aplicaOperator(float x, float y, char op) {
    switch (op) {
    case '+': return suma(x, y); 
    case '-': return diferenta(x, y); 
    case '*': return multiply(x, y);
    case '/': return divide(x, y); 
    case '%': return xmoduloy(x, y); 
    case '#': return diferite(x, y);
    case '<': return smaller(x, y); 
    case '>': return larger(x, y); 
    case '^': return power(x, y);
    case '@': return egale(x, y); 
    case '!': return smallerEqual(x, y); 
    case '$': return largerEqual(x, y);
    }
    return 0;
}

void evaluareExpresie(block* b) {
    string expresie; 
    char caracterInainteDeEgal = 'a'; 
    expresie = b->expresie; 
    int len = expresie.size();
    if (!expresiaEsteScrisaCorect(expresie, b)) { 
        cout << "expresie scrisa gresit la blocul " << b->id << "!!!\n"; 
        return; 
    }
    stack<float> operanzi; 
    stack<char> operatori; 
    int pozitieStartExpresie = 0;

    if (b->blockType == ATRIBUIRE) {
        bool foundVariabila = false, expresieIncepeCorect = false;
        for (int i = 0; i < len; i++) {
            if (esteCaracter(expresie[i]) && !foundVariabila) { 
                caracterInainteDeEgal = expresie[i]; 
                foundVariabila = true; 
            }
            else if (expresie[i] == '=') {
                if (!foundVariabila) { 
                    cout << "atribuire gresita la blocul " << b->id << "!!!!\n"; 
                    amGasitEroare = true; 
                    return; 
                }
                for (int j = i + 1; j < len && !expresieIncepeCorect; j++) {
                    if (expresie[j] != ' ' && expresie[j] != '=') { 
                        expresieIncepeCorect = true; 
                        pozitieStartExpresie = j; 
                    }
                    else if (expresie[j] == '=') { 
                        cout << "atribuire gresita la blocul " << b->id << "!!!!\n"; 
                        amGasitEroare = true;
                        return; 
                    }
                }
                if (!expresieIncepeCorect) { 
                    cout << "atribuire gresita la blocul " << b->id << "!!!!\n"; 
                    amGasitEroare = true; 
                    return; 
                }
            }
        }
    }
    len = expresie.size(); if (len == 0) { 
        amGasitEroare = true; 
        return; 
    }
    while (pozitieStartExpresie < len && expresie[pozitieStartExpresie] == ' ') 
        pozitieStartExpresie++;
    if (pozitieStartExpresie == len) { 
        amGasitEroare = true; 
        return; 
    }

    for (int i = pozitieStartExpresie; i < len; ) {
        if (expresie[i] == ' ') 
            i++;
        else if (esteCifra(expresie[i])) {
            string numar = ""; 
            while (i < len && (esteCifra(expresie[i]) || expresie[i] == '.')) { 
                numar += expresie[i]; 
                i++; 
            }
            operanzi.push(stof(numar));
        }
        else if (esteCaracter(expresie[i])) {
            if (esteFunctie(expresie[i])) {
                if (i + 1 < len && expresie[i + 1] == '(') { 
                    operatori.push(expresie[i]);
                    i++; 
                }
                else { 
                    operanzi.push(valoriVariabile[expresie[i] - 'a']);
                    i++; 
                }
            }
            else { 
                operanzi.push(valoriVariabile[expresie[i] - 'a']);
                i++;
            }
        }
        else if (expresie[i] == '(') { 
            operatori.push(expresie[i]); 
            i++;
        }
        else if (expresie[i] == ')') {
            while (!operatori.empty() && operatori.top() != '(') {
                if (operanzi.size() < 2) { 
                    amGasitEroare = true; 
                    return; 
                } 
                float n1 = operanzi.top();
                operanzi.pop();
                float n2 = operanzi.top();
                operanzi.pop();
                char op = operatori.top(); 
                operatori.pop(); 
                if (op == '=') 
                    operatori.pop();
                operanzi.push(aplicaOperator(n2, n1, op));
            }
            if (!operatori.empty() && operatori.top() == '(') operatori.pop();
            if (!operatori.empty() && esteFunctie(operatori.top())) {
                if (operanzi.empty()) { 
                    amGasitEroare = true; 
                    return; 
                } 
                char func = operatori.top(); operatori.pop(); float val = operanzi.top(); operanzi.pop();
    switch (func) { case 'l': val = logaritm(val); break; case 'r': val = radical(val); break; case 'a': val = modul(val); break; case 'c': val = cosinus(val); break; case 's': val = sinus(val); }
                            operanzi.push(val);
            }
            i++;
        }
        else if (expresie[i] == '=' && i + 1 < len && expresie[i + 1] == '=') {
            while (!operatori.empty() && operatori.top() != '(' && prioritateOperatori('@') <= prioritateOperatori(operatori.top())) {
                if (operanzi.size() < 2) { 
                    amGasitEroare = true; 
                    return; 
                } 
                float n2 = operanzi.top(); 
                operanzi.pop(); 
                float n1 = operanzi.top();
                operanzi.pop();
                char op = operatori.top();
                operatori.pop(); 
                operanzi.push(aplicaOperator(n1, n2, op));
            }
            operatori.push('@'); 
            i += 2;
        }
        else if (expresie[i] == '!' && i + 1 < len && expresie[i + 1] == '=') {
            while (!operatori.empty() && operatori.top() != '(' && prioritateOperatori('#') <= prioritateOperatori(operatori.top())) {
                if (operanzi.size() < 2) {
                    amGasitEroare = true; 
                    return; 
                }
                float n2 = operanzi.top();
                operanzi.pop();
                float n1 = operanzi.top();
                operanzi.pop();
                char op = operatori.top(); 
                operatori.pop(); operanzi.push(aplicaOperator(n1, n2, op));
            }
            operatori.push('#'); i += 2;
        }
        else if (expresie[i] == '<' && i + 1 < len && expresie[i + 1] == '=') {
            while (!operatori.empty() && operatori.top() != '(' && prioritateOperatori('!') <= prioritateOperatori(operatori.top())) {
                if (operanzi.size() < 2) { 
                    amGasitEroare = true; 
                    return; }
                float n2 = operanzi.top();
                operanzi.pop(); 
                float n1 = operanzi.top();
                operanzi.pop();
                char op = operatori.top();
                operatori.pop();
                operanzi.push(aplicaOperator(n1, n2, op));
            }
            operatori.push('!'); i += 2;
        }
        else if (expresie[i] == '>' && i + 1 < len && expresie[i + 1] == '=') {
            while (!operatori.empty() && operatori.top() != '(' && prioritateOperatori('$') <= prioritateOperatori(operatori.top())) {
                if (operanzi.size() < 2) {
                    amGasitEroare = true; 
                    return; 
                }
                float n2 = operanzi.top();
                operanzi.pop(); 
                float n1 = operanzi.top();
                operanzi.pop();
                char op = operatori.top();
                operatori.pop(); 
                operanzi.push(aplicaOperator(n1, n2, op));
            }
            operatori.push('$'); i += 2;
        }
        else if (expresie[i] == '-' && (i == pozitieStartExpresie || expresie[i - 1] == '(' || esteOperator(expresie[i - 1]))) {
            operanzi.push(0); 
            operatori.push('-'); 
            i++;
        }
        else if (esteOperator(expresie[i])) {
            while (!operatori.empty() && operatori.top() != '(' && (prioritateOperatori(expresie[i]) <= prioritateOperatori(operatori.top()))) {
                if (operanzi.size() < 2) { 
                    amGasitEroare = true;
                    return; 
                }
                float n1 = operanzi.top();
                operanzi.pop();
                float n2 = operanzi.top(); 
                operanzi.pop();
                char op = operatori.top(); 
                operatori.pop(); 
                if (op == ' ') 
                    operatori.pop();
                operanzi.push(aplicaOperator(n2, n1, op));
            }
            operatori.push(expresie[i]); i++;
        }
    }

    while (!operatori.empty() && (operanzi.size() >= 2)) {
        float n1 = operanzi.top();
        operanzi.pop(); 
        float n2 = operanzi.top(); 
        operanzi.pop();
        char op = operatori.top(); 
        operatori.pop(); 
        if (op == ' ') 
            operatori.pop();
        operanzi.push(aplicaOperator(n2, n1, op));
    }

    if (!operanzi.empty()) {
        // Valoarea finala e operanzi.top()
    }
    else {
        amGasitEroare = true; return; // CRASH FIX
    }

    if (b->blockType == ATRIBUIRE) {
        cout << "variabila " << caracterInainteDeEgal << " a primit valoarea " << operanzi.top() << "\n";
        valoriVariabile[(int)(caracterInainteDeEgal - 'a')] = operanzi.top();
    }
    else if (b->blockType == DECIZIE) {
        if (operanzi.top() != 0) {
            cout << "conditia (" << expresie << ") e adevarata..\n";
            b->valuareBlock = true; b->next = b->trueNext;
        }
        else {
            cout << "conditia (" << expresie << ") e falsa..\n";
            b->valuareBlock = false; b->next = b->falseNext;
        }
    }
}

void parcurgereShema() {
    block* b; b = sch.startSchema;
    if (b == NULL || b->blockType != START) { 
        cout << "schema trebuie sa inceapa cu start!!";
        return; 
    }
    amGasitEroare = false; 
    for (int i = 0; i < 30; i++)
        valoriVariabile[i] = 0;
    int steps = 0;
    while (b != NULL && b->blockType != STOP && steps < 5000) {
        steps++;
        if (b->blockType == READ) citirePentruBlock(b->expresie);
        else if (b->blockType == PRINT) afisarePentruBlock(b->expresie);
        else if (b->blockType == ATRIBUIRE || b->blockType == DECIZIE) evaluareExpresie(b);
        if (amGasitEroare) { 
            cout << "oprim programul, schema gresita..\n";
            return; 
        }
        b = b->next;
    }
    if (steps >= 5000) 
        cout << "TIMEOUT: Posibila bucla infinita.\n";
    cout << "Executie finalizata.\n";
}

bool amPusReturn;

vector<block*> vectPtWhile;
bool verificareWhile(block* currentBlock, block* theCondBlock) {
    for (auto b : vectPtWhile) {
        if (b == currentBlock) {
            return false;
        }
    }
    if (currentBlock == NULL) {
        return false;
    }
    if (currentBlock == theCondBlock) {
        return true;
    }
    if (currentBlock->blockType == STOP) {
        return false;
    }
    vectPtWhile.push_back(currentBlock);
    if (currentBlock->blockType == DECIZIE) {
        return (verificareWhile(currentBlock->falseNext, theCondBlock) ||
            verificareWhile(currentBlock->trueNext, theCondBlock));
    } else {
        return verificareWhile(currentBlock->next, theCondBlock);
    }
}

void afiseazaExpresieCorect(string sir) {
    int len = sir.length();
    for (int i = 0; i < len; i++) {
        if (esteCaracter(sir[i])) {
            if (i + 1 < len && sir[i + 1] == '(') {
                switch (sir[i]) {
                case 'r': {
                    cout << "sqrt";
                    break;
                }
                case 'l': {
                    cout << "log";
                    break;
                }
                case 'c': {
                    cout << "cos";
                    break;
                }
                case 's': {
                    cout << "sin";
                    break;
                }
                case 'a': {
                    cout << "abs";
                    break;
                }
                }
            } else {
                cout << sir[i];
            }
        } else {
            cout << sir[i];
        }
    }
}

void afiseazaBlockul(block* b, int spatii) {
    if (b == NULL) 
        return;
    if (b->vizitat == true) 
        return;
    b->vizitat = true;
    string spaceToPut = ""; 
    for (int i = 1; i <= spatii; i++)
        spaceToPut += "  ";

    switch (b->blockType) {
    case STOP: { 
        cout << spaceToPut << "return 0;\n";
        amPusReturn = true;
        break; 
    }
    case READ: {
        cout << spaceToPut << "cin >> ";
        string sir = b->expresie; 
        bool estePrimulCaracter = true; 
        int len = sir.length();
        for (int i = 0; i < len; ) {
            if (esteCaracter(sir[i])) {
                if ((i == len - 1) || (i + 1 < len && !esteCaracter(sir[i + 1]))) {
                    if (!estePrimulCaracter) 
                        cout << " >> ";
                    estePrimulCaracter = false;
                    cout << sir[i];
                    i++;
                }
                else { 
                    while (i < len && esteCaracter(sir[i]))
                        i++;
                }
            }
            else i++;
        }
        cout << ";\n";
        afiseazaBlockul(b->next, spatii);
        break;
    }
    case PRINT: {
        cout << spaceToPut << "cout <<  ";
        string sir = b->expresie;
        bool estePrimulCaracter = true;
        int len = sir.length();
        for (int i = 5; i < len; ) {
            if (sir[i] != ',') {
                if (!estePrimulCaracter) {
                    cout << " << ";
                }
                estePrimulCaracter = false;
                while (i < len && sir[i] != ',') {
                    if (esteCaracter(sir[i]) && i + 1 < len && sir[i + 1] == '(') {
    switch (sir[i]) { case 'l': cout << "log"; break; case 's': cout << "sin"; break; case 'c': cout << "cos"; break; case 'a': cout << "abs"; break; case 'r': cout << "sqrt"; break; }
                    }
                    else {
                        cout << sir[i];
                        i++;
                    }
                }
            }
            else { 
                /**if (!estePrimulCaracter) {
                    cout << " << ";
                }
                estePrimulCaracter = false;*/
                i++; 
            }
        }
        cout << ";\n"; 
        afiseazaBlockul(b->next, spatii); 
        break;
    }
    case ATRIBUIRE: { 
        cout << spaceToPut; 
        afiseazaExpresieCorect(b->expresie);
        cout << ";\n";
        afiseazaBlockul(b->next, spatii); 
        break; 
    }
    case DECIZIE: {
        /**block* p = b; p = b->falseNext;
        while (p != NULL && p->blockType != STOP && p != b) p = p->next;
        if (p != NULL && p == b) {
            cout << spaceToPut << "while( !( " << b->expresie << ") ) {\n";
            afiseazaBlockul(b->falseNext, spatii + 2);
            amPusReturn = false;
            cout << spaceToPut << "} \n";
            afiseazaBlockul(b->trueNext, spatii);
            amPusReturn = false;
        }
        else {
            p = b->trueNext;
            while (p != NULL && p->blockType != STOP && p != b) 
                p = p->next;
            if (p != NULL && p == b) {
                cout << spaceToPut << "while( " << b->expresie << ") {\n";
                afiseazaBlockul(b->trueNext, spatii + 2); 
                cout << spaceToPut << "} \n";
                afiseazaBlockul(b->falseNext, spatii);
            }
            else {
                cout << spaceToPut << "if ( " << b->expresie << ") {\n";
                afiseazaBlockul(b->trueNext, spatii + 2);
                amPusReturn = false;
                cout << spaceToPut << "} else {\n";
                afiseazaBlockul(b->falseNext, spatii + 2); 
                amPusReturn = false;
                cout << spaceToPut << "}\n";
            }
        }*/
        //trebuie sa verific daca nu cumva e while
        vectPtWhile.clear();
        bool esteWhile = verificareWhile(b->trueNext, b);
        if (esteWhile == true) {
            //sageata de true ma intoarce in while, deci cond din while e adevarata
            cout << spaceToPut << "while( ";
            afiseazaExpresieCorect(b->expresie);
            cout << " ) { \n";
            afiseazaBlockul(b->trueNext, spatii + 2);
            amPusReturn = false;
            cout << spaceToPut << "}\n";
            afiseazaBlockul(b->falseNext, spatii);
            amPusReturn = false;
        } else {
            esteWhile = false;
            esteWhile = verificareWhile(b->falseNext, b);
            if (esteWhile == true) {
                cout << spaceToPut << "while( !(";
                afiseazaExpresieCorect(b->expresie);
                cout << ") ) {\n";
                afiseazaBlockul(b->falseNext, spatii + 2);
                amPusReturn = false;
                cout << spaceToPut << "}\n";
                afiseazaBlockul(b->trueNext, spatii);
                amPusReturn = false;
            }
            else {
                cout << spaceToPut << "if ( ";
                afiseazaExpresieCorect(b->expresie);
                cout << ") {\n";
                afiseazaBlockul(b->trueNext, spatii + 2);
                amPusReturn = false;
                cout << spaceToPut << "} else {\n";
                afiseazaBlockul(b->falseNext, spatii + 2);
                amPusReturn = false;
                cout << spaceToPut << "}\n";
            }
        }
    }
    }
}

void reseteazaVizitat(block* b) {
    if (b == NULL || b->vizitat == false) 
        return;
    b->vizitat = false;
    if (b->blockType == DECIZIE) { 
        reseteazaVizitat(b->trueNext); 
        reseteazaVizitat(b->falseNext); 
    }
    else { 
        reseteazaVizitat(b->next); 
    }
}

void afisareCodCPP() {
    if (sch.startSchema == NULL) { 
        cout << "program inexistent!!!\n";
        return; 
    }
    if ((sch.startSchema)->blockType != START) { 
        cout << "schema incorecta (Lipsa START)!!!\n"; 
        return; 
    }
    cout << "#include <iostream>\nusing namespace std;\nint main() {\n";
    cout << "  float ";
    for (char c = 'a'; c <= 'z'; c++)
        cout << c << (c == 'z' ? ";\n" : ", ");
    reseteazaVizitat(sch.startSchema);
    afiseazaBlockul(sch.startSchema->next, 1);
    if (!amPusReturn) {
        cout << "return 0;\n";
    }
    cout << "}\n\n";
}

const sf::Color BG_COLOR(255, 220, 230);
const sf::Color PANEL_FILL_COLOR(255, 180, 200);
const sf::Color PANEL_HOVER_COLOR(235, 140, 160);
const sf::Color BORDER_AND_TEXT_COLOR(sf::Color::Black);
const sf::Color SCROLLBAR_THUMB(100, 50, 70);

const sf::Color CLR_START_STOP(255, 200, 200);
const sf::Color CLR_DECISION(255, 255, 200);
const sf::Color CLR_IO(200, 255, 200);
const sf::Color CLR_CALC(200, 230, 255);
const sf::Color CLR_SELECTED_SOURCE(100, 255, 100);
const sf::Color CLR_TEXT_FOCUS(255, 165, 0);

enum class VisualBlockType { Start, Stop, Intrare, Iesire, Calcul, Decizie };
enum class ConnectionType { Normal, TrueBranch, FalseBranch };
enum class Alignment { Center, TopLeft };

class UiPanel {
public:
    sf::RectangleShape shape;
    sf::Text text;
    bool visible = true;
    bool isScrollable = false;
    float scrollOffset = 0.f;
    float maxScroll = 0.f;
    sf::View panelView;

    UiPanel(float x, float y, float w, float h, const string& str, const sf::Font& font, unsigned int textSize, Alignment align, bool scrollable = false)
        : text(font), isScrollable(scrollable)
    {
        shape.setPosition({ x, y });
        shape.setSize({ w, h });
        shape.setFillColor(PANEL_FILL_COLOR);
        shape.setOutlineThickness(2.f);
        shape.setOutlineColor(BORDER_AND_TEXT_COLOR);

        text.setString(str);
        text.setCharacterSize(textSize);
        text.setFillColor(BORDER_AND_TEXT_COLOR);

        if (!isScrollable) {
            sf::FloatRect b = text.getLocalBounds();
            text.setOrigin({ 0.f, 0.f });
            if (align == Alignment::Center) {
                text.setOrigin({ b.position.x + b.size.x / 2.f, b.position.y + b.size.y / 2.f });
                text.setPosition({ x + w / 2.f, y + h / 2.f });
            }
            else if (align == Alignment::TopLeft) {
                text.setPosition({ x + 10.f, y + 10.f });
            }
        }
        else {
            text.setPosition({ 0.f, 0.f });
            float vpX = x / 1200.f; float vpY = y / 800.f; float vpW = w / 1200.f; float vpH = h / 800.f;
            panelView.setViewport(sf::FloatRect({ vpX + 0.005f, vpY + 0.005f }, { vpW - 0.01f, vpH - 0.01f }));
            panelView.setSize({ w - 10.f, h - 10.f });
            panelView.setCenter({ (w - 10.f) / 2.f, (h - 10.f) / 2.f });
        }
    }

    void setTextString(const string& s) {
        text.setString(s);
        if (isScrollable) {
            float ch = text.getLocalBounds().size.y + 20.f; float vh = shape.getSize().y;
            maxScroll = (ch > vh) ? ch - vh : 0.f;
        }
    }

    void scroll(float delta) {
        if (!isScrollable || maxScroll <= 0) return;
        scrollOffset -= delta * 30.f;
        if (scrollOffset < 0.f) scrollOffset = 0.f;
        if (scrollOffset > maxScroll) scrollOffset = maxScroll;
        panelView.setCenter({ panelView.getSize().x / 2.f, panelView.getSize().y / 2.f + scrollOffset });
    }

    bool isMouseOver(float mx, float my) const { return visible && shape.getGlobalBounds().contains({ mx, my }); }
    void updateHoverState(bool h) { shape.setFillColor(h ? PANEL_HOVER_COLOR : PANEL_FILL_COLOR); }
    void setFillColor(sf::Color c) { shape.setFillColor(c); }

    void draw(sf::RenderTarget& t) const {
        if (!visible) return;
        t.draw(shape);
        if (isScrollable) {
            sf::View old = t.getView(); t.setView(panelView); t.draw(text); t.setView(old);
            if (maxScroll > 0) {
                float ph = shape.getSize().y; float th = max(20.f, (ph / (ph + maxScroll)) * ph);
                float ty = shape.getPosition().y + 2.f + (scrollOffset / maxScroll) * (ph - th - 4.f);
                sf::RectangleShape bar({ 8.f, th }); bar.setPosition({ shape.getPosition().x + shape.getSize().x - 10.f, ty });
                bar.setFillColor(sf::Color(100, 50, 70)); t.draw(bar);
            }
        }
        else if (text.getString().getSize() > 0) t.draw(text);
    }
};

class VisualBlock {
public:
    VisualBlockType type;
    sf::ConvexShape shape;
    sf::Text text;
    string userInput;
    int id;
    static int nextId;
    block* backendBlockPtr = nullptr;

    VisualBlock(float x, float y, VisualBlockType t, const sf::Font& font) : type(t), text(font) {
        id = nextId++;
        float w = 140.f, h = 60.f;
        shape.setPosition({ x, y }); shape.setOutlineThickness(0.f);
        sf::Color c = CLR_CALC;

        switch (type) {
        case VisualBlockType::Start: case VisualBlockType::Stop:
            shape.setPointCount(8); c = CLR_START_STOP; {
                float k = 15.f;
                shape.setPoint(0, { k,0.f }); shape.setPoint(1, { w - k,0.f }); shape.setPoint(2, { w,k }); shape.setPoint(3, { w,h - k });
                shape.setPoint(4, { w - k,h }); shape.setPoint(5, { k,h }); shape.setPoint(6, { 0.f,h - k }); shape.setPoint(7, { 0.f,k });
            }
            userInput = (type == VisualBlockType::Start ? "START" : "STOP"); break;
        case VisualBlockType::Decizie:
            shape.setPointCount(4); c = CLR_DECISION;
            shape.setPoint(0, { w / 2.f,0.f }); shape.setPoint(1, { w,h / 2.f }); shape.setPoint(2, { w / 2.f,h }); shape.setPoint(3, { 0.f,h / 2.f });
            userInput = "x < 10"; break;
        case VisualBlockType::Intrare:
            shape.setPointCount(4); c = CLR_IO; {
                float k = 20.f;
                shape.setPoint(0, { k,0.f }); shape.setPoint(1, { w,0.f }); shape.setPoint(2, { w - k,h }); shape.setPoint(3, { 0.f,h });
            }
            userInput = "citeste x"; break;
        case VisualBlockType::Iesire:
            shape.setPointCount(4); c = CLR_IO; {
                float k = 20.f;
                shape.setPoint(0, { k,0.f }); shape.setPoint(1, { w,0.f }); shape.setPoint(2, { w - k,h }); shape.setPoint(3, { 0.f,h });
            }
            userInput = "scrie x"; break;
        default:
            shape.setPointCount(4); c = CLR_CALC;
            shape.setPoint(0, { 0.f,0.f }); shape.setPoint(1, { w,0.f }); shape.setPoint(2, { w,h }); shape.setPoint(3, { 0.f,h });
            userInput = "x = x + 1"; break;
        }
        shape.setFillColor(c);
        text.setString(userInput); text.setCharacterSize(14); text.setFillColor(sf::Color::Black);
        centerText();
    }

    void centerText() {
        sf::FloatRect b = text.getLocalBounds(); sf::Vector2f p = shape.getPosition();
        text.setOrigin({ b.position.x + b.size.x / 2.f, b.position.y + b.size.y / 2.f });
        text.setPosition({ p.x + 70.f, p.y + 30.f });
    }
    void setPosition(float x, float y) { shape.setPosition({ x, y }); centerText(); }
    void setHighlight(int s) {
        if (s == 0) { shape.setOutlineThickness(0.f); }
        else if (s == 1) { shape.setFillColor(CLR_SELECTED_SOURCE); }
        else { shape.setOutlineThickness(3.f); shape.setOutlineColor(CLR_TEXT_FOCUS); }
        if (s == 0) {
            if (type == VisualBlockType::Start || type == VisualBlockType::Stop) shape.setFillColor(CLR_START_STOP);
            else if (type == VisualBlockType::Decizie) shape.setFillColor(CLR_DECISION);
            else if (type == VisualBlockType::Intrare || type == VisualBlockType::Iesire) shape.setFillColor(CLR_IO);
            else shape.setFillColor(CLR_CALC);
        }
    }
    bool contains(float x, float y) { return shape.getGlobalBounds().contains({ x, y }); }
    void draw(sf::RenderTarget& t) const { t.draw(shape); t.draw(text); }
};
int VisualBlock::nextId = 0;

class VisualConnection {
public:
    VisualBlock* start;
    VisualBlock* end;
    vector<sf::RectangleShape> segments;
    sf::ConvexShape arrow;
    ConnectionType cType;
    sf::Text label;

    VisualConnection(VisualBlock* s, VisualBlock* e, ConnectionType t, const sf::Font& f) : start(s), end(e), cType(t), label(f) {
        arrow.setPointCount(3); arrow.setPoint(0, { 0.f,0.f }); arrow.setPoint(1, { -12.f,-6.f }); arrow.setPoint(2, { -12.f,6.f }); arrow.setFillColor(sf::Color::Black);
        label.setCharacterSize(16); label.setStyle(sf::Text::Bold); updateLabel();
    }
    void updateLabel() {
        if (cType == ConnectionType::TrueBranch) { label.setString("DA"); label.setFillColor(sf::Color(0, 150, 0)); }
        else if (cType == ConnectionType::FalseBranch) { label.setString("NU"); label.setFillColor(sf::Color(200, 0, 0)); }
        else label.setString("");
    }
    void toggle() {
        if (start->type != VisualBlockType::Decizie) return;
        if (cType == ConnectionType::TrueBranch) cType = ConnectionType::FalseBranch;
        else if (cType == ConnectionType::FalseBranch) cType = ConnectionType::TrueBranch;
        updateLabel();
    }
    void update(const vector<unique_ptr<VisualBlock>>& blocks) {
        segments.clear();
        sf::FloatRect b1 = start->shape.getGlobalBounds(), b2 = end->shape.getGlobalBounds();
        sf::Vector2f sp, ep;

        bool rightSide = (cType == ConnectionType::FalseBranch);
        if (rightSide) sp = { b1.position.x + b1.size.x, b1.position.y + b1.size.y / 2.f };
        else sp = { b1.position.x + b1.size.x / 2.f, b1.position.y + b1.size.y };

        ep = { b2.position.x + b2.size.x / 2.f, b2.position.y };
        if (b2.position.y < b1.position.y) ep.y = b2.position.y + b2.size.y + 10.f;

        vector<sf::Vector2f> pts; pts.push_back(sp);

        float minX = 10000.f, maxX = -10000.f;
        for (auto& b : blocks) {
            float bx = b->shape.getPosition().x;
            if (bx < minX) minX = bx; if (bx + b->shape.getGlobalBounds().size.x > maxX) maxX = bx + b->shape.getGlobalBounds().size.x;
        }
        minX -= 50.f; maxX += 50.f;

        bool blocked = false;
        sf::FloatRect lineRect({ min(sp.x, ep.x), min(sp.y, ep.y) }, { abs(sp.x - ep.x), abs(sp.y - ep.y) });
        for (auto& b : blocks) {
            if (b.get() == start || b.get() == end) continue;
            sf::FloatRect padded({ b->shape.getPosition().x - 15.f, b->shape.getPosition().y - 15.f }, { b->shape.getGlobalBounds().size.x + 30.f, b->shape.getGlobalBounds().size.y + 30.f });
            if (lineRect.findIntersection(padded).has_value())
                blocked = true;
        }

        if (!blocked && !rightSide) {
            pts.push_back({ sp.x, (sp.y + ep.y) / 2.f });
            pts.push_back({ ep.x, (sp.y + ep.y) / 2.f });
        }
        else {
            float tx = (rightSide || ep.x > sp.x) ? maxX : minX;
            pts.push_back({ tx, sp.y });
            pts.push_back({ tx, ep.y });
        }
        pts.push_back(ep);

        for (size_t i = 0; i < pts.size() - 1; ++i) {
            sf::Vector2f diff = pts[i + 1] - pts[i]; float len = sqrt(diff.x * diff.x + diff.y * diff.y);
            if (len < 1.f)continue;
            sf::RectangleShape r({ len, 2.f }); r.setFillColor(sf::Color::Black); r.setPosition(pts[i]);
            r.setRotation(sf::degrees(atan2(diff.y, diff.x) * 180.f / 3.14159f));
            segments.push_back(r);
        }
        if (pts.size() >= 2) {
            sf::Vector2f l = pts.back(), p = pts[pts.size() - 2];
            arrow.setPosition(l); arrow.setRotation(sf::degrees(atan2(l.y - p.y, l.x - p.x) * 180.f / 3.14159f));
        }
        if (cType != ConnectionType::Normal && pts.size() > 1) label.setPosition({ pts[0].x + 10.f, pts[0].y - 10.f });
    }
    bool contains(float x, float y) { for (auto& s : segments) if (s.getGlobalBounds().contains({ x,y })) return true; return false; }
    void draw(sf::RenderTarget& t) const { for (auto& s : segments) t.draw(s); t.draw(arrow); if (cType != ConnectionType::Normal) t.draw(label); }
};

vector<block*> backendBlocksPool;

void ConvertToBackend(const vector<unique_ptr<VisualBlock>>& vBlocks, const vector<unique_ptr<VisualConnection>>& vConns) {
    for (auto b : backendBlocksPool) delete b;
    backendBlocksPool.clear();
    sch.startSchema = nullptr; sch.endSchema = nullptr;

    for (auto& vb : vBlocks) {
        block* nb = new block();
        nb->id = (int)vb->userInput.length();
        nb->expresie = vb->userInput;

        if (vb->type == VisualBlockType::Start) nb->blockType = START;
        else if (vb->type == VisualBlockType::Stop) nb->blockType = STOP;
        else if (vb->type == VisualBlockType::Intrare) nb->blockType = READ;
        else if (vb->type == VisualBlockType::Iesire) nb->blockType = PRINT;
        else if (vb->type == VisualBlockType::Calcul) nb->blockType = ATRIBUIRE;
        else if (vb->type == VisualBlockType::Decizie) nb->blockType = DECIZIE;

        backendBlocksPool.push_back(nb);
        vb->backendBlockPtr = nb;

        if (nb->blockType == START) sch.startSchema = nb;
        if (nb->blockType == STOP) sch.endSchema = nb;
    }

    for (auto& c : vConns) {
        block* src = c->start->backendBlockPtr;
        block* dst = c->end->backendBlockPtr;

        if (src && dst) {
            if (src->blockType == DECIZIE) {
                if (c->cType == ConnectionType::TrueBranch) src->trueNext = dst;
                else src->falseNext = dst;
            }
            else {
                src->next = dst;
            }
        }
    }
}

// SAVE/LOAD Visual
void saveSchema(const vector<unique_ptr<VisualBlock>>& blocks, const vector<unique_ptr<VisualConnection>>& connections) {
    ofstream out("schema.txt");
    if (!out.is_open()) return;
    out << blocks.size() << "\n";
    for (const auto& b : blocks) {
        out << b->id << " " << (int)b->type << " " << b->shape.getPosition().x << " " << b->shape.getPosition().y << " " << b->userInput << "\n";
    }
    out << connections.size() << "\n";
    for (const auto& c : connections) {
        out << c->start->id << " " << c->end->id << " " << (int)c->cType << "\n";
    }
}

void loadSchema(vector<unique_ptr<VisualBlock>>& blocks, vector<unique_ptr<VisualConnection>>& connections, const sf::Font& font) {
    ifstream in("schema.txt");
    if (!in.is_open()) return;
    connections.clear(); blocks.clear();
    map<int, VisualBlock*> idMap;
    int bCount; in >> bCount; int maxId = 0;

    for (int i = 0; i < bCount; ++i) {
        int id, t; float x, y;
        in >> id >> t >> x >> y;
        char space = in.get();
        string txt; getline(in, txt); txt = trim(txt);
        auto b = make_unique<VisualBlock>(x, y, (VisualBlockType)t, font);
        b->userInput = txt; b->text.setString(txt); b->centerText(); b->id = id;
        if (id > maxId) maxId = id;
        idMap[id] = b.get();
        blocks.push_back(move(b));
    }
    VisualBlock::nextId = maxId + 1;
    int cCount; in >> cCount;
    for (int i = 0; i < cCount; ++i) {
        int s, e, ct; in >> s >> e >> ct;
        if (idMap.count(s) && idMap.count(e)) {
            connections.push_back(make_unique<VisualConnection>(idMap[s], idMap[e], (ConnectionType)ct, font));
        }
    }
}

void exportToPng(const vector<unique_ptr<VisualBlock>>& blocks, const vector<unique_ptr<VisualConnection>>& conns) {
    if (blocks.empty()) return;
    float minX = 10000.f, minY = 10000.f, maxX = -10000.f, maxY = -10000.f;
    for (const auto& b : blocks) {
        auto bounds = b->shape.getGlobalBounds();
        if (bounds.position.x < minX) minX = bounds.position.x;
        if (bounds.position.y < minY) minY = bounds.position.y;
        if (bounds.position.x + bounds.size.x > maxX) maxX = bounds.position.x + bounds.size.x;
        if (bounds.position.y + bounds.size.y > maxY) maxY = bounds.position.y + bounds.size.y;
    }
    float pad = 50.f; minX -= pad; minY -= pad; maxX += pad; maxY += pad;
    sf::RenderTexture rt;
    if (!rt.resize({ (unsigned int)(maxX - minX), (unsigned int)(maxY - minY) })) return;
    sf::View v; v.setCenter({ minX + (maxX - minX) / 2.f, minY + (maxY - minY) / 2.f });
    v.setSize({ maxX - minX, maxY - minY });
    rt.setView(v); rt.clear(BG_COLOR);
    for (const auto& c : conns) c->draw(rt);
    for (const auto& b : blocks) b->draw(rt);
    rt.display();
    rt.getTexture().copyToImage().saveToFile("diagram.png");
}

int main() {
    //std::cout << "Current path: " << std::filesystem::current_path() << std::endl;
    std::string fontPath = "Roboto-Regular.ttf";
    if (!std::filesystem::exists(fontPath)) {
        std::cerr << "Fisierul " << fontPath << " NU exista aici!" << std::endl;
    }
    else {
        std::cout << "Fisierul " << fontPath << " exista." << std::endl;
    }
    //std::cout << "Current path: " << std::filesystem::current_path() << std::endl;
    //std::cout << "Current path: " << std::filesystem::current_path() << "\n";
    sf::RenderWindow window(sf::VideoMode({ 1200, 800 }), "InterSchema");
    window.setFramerateLimit(60);
    //arial.ttf
    sf::Font font;
    //if (!font.openFromFile("arial")) return -1;
    if (!font.openFromFile("C:/Users/Elizoi/Documents/C# aparent/interschemProject/arial.ttf")) {
        cerr << "Nu am putut incarca fontul arial.ttf!\n";
        return -1;
    }

    vector<unique_ptr<UiPanel>> ui;
    ui.push_back(make_unique<UiPanel>(10.f, 10.f, 200.f, 50.f, "InterSchema", font, 24, Alignment::Center));

    vector<unique_ptr<UiPanel>> btns;
    btns.push_back(make_unique<UiPanel>(220.f, 10.f, 480.f, 50.f, "SALVEAZA", font, 16, Alignment::Center)); // 0
    btns.push_back(make_unique<UiPanel>(710.f, 10.f, 480.f, 50.f, "INCARCA", font, 16, Alignment::Center)); // 1
    btns.push_back(make_unique<UiPanel>(10.f, 70.f, 200.f, 50.f, "RESET", font, 16, Alignment::Center)); // 2
    btns.push_back(make_unique<UiPanel>(10.f, 130.f, 200.f, 50.f, "ADAUGA BLOC >", font, 16, Alignment::Center)); // 3
    btns.push_back(make_unique<UiPanel>(10.f, 190.f, 200.f, 50.f, "CONECTARE", font, 16, Alignment::Center)); // 4
    btns.push_back(make_unique<UiPanel>(10.f, 250.f, 200.f, 50.f, "STERGE", font, 16, Alignment::Center)); // 5
    btns.push_back(make_unique<UiPanel>(10.f, 580.f, 380.f, 40.f, "GENEREAZA COD", font, 16, Alignment::Center)); // 6
    btns.push_back(make_unique<UiPanel>(400.f, 580.f, 380.f, 40.f, "RULEAZA OUTPUT", font, 16, Alignment::Center)); // 7
    btns.push_back(make_unique<UiPanel>(790.f, 580.f, 400.f, 40.f, "EXPORT PNG", font, 16, Alignment::Center)); // 8

    vector<unique_ptr<UiPanel>> menu;
    string bNames[] = { "Start","Stop","Intrare","Iesire","Calcul","Decizie" };
    for (int i = 0; i < 6; i++) {
        menu.push_back(make_unique<UiPanel>(30.f, 320.f + (i * 45.f), 180.f, 40.f, toUppercase(bNames[i]), font, 14, Alignment::Center));
        menu.back()->visible = false;
    }

    ui.push_back(make_unique<UiPanel>(220.f, 70.f, 960.f, 500.f, "", font, 16, Alignment::Center)); // Canvas
    sf::FloatRect canvasRect({ 220.f, 70.f }, { 960.f, 500.f });

    ui.push_back(make_unique<UiPanel>(10.f, 630.f, 580.f, 160.f, "// Cod Generat", font, 14, Alignment::TopLeft, true)); // Left Log
    ui.push_back(make_unique<UiPanel>(600.f, 630.f, 580.f, 160.f, "Output...", font, 14, Alignment::TopLeft, true)); // Right Log

    vector<unique_ptr<VisualBlock>> vBlocks;
    vector<unique_ptr<VisualConnection>> vConns;

    bool menuOpen = false, connMode = false;
    VisualBlock* dragged = nullptr, * connSrc = nullptr, * focused = nullptr;
    sf::Vector2f dragOff;

    while (window.isOpen()) {
        while (const optional event = window.pollEvent()) {
            if (event->is<sf::Event::Closed>()) window.close();
            else if (const auto* key = event->getIf<sf::Event::KeyPressed>()) {
                if (key->code == sf::Keyboard::Key::Delete && focused) {
                    vConns.erase(remove_if(vConns.begin(), vConns.end(), [&](auto& c) {return c->start == focused || c->end == focused; }), vConns.end());
                    if (connSrc == focused) connSrc = nullptr;
                    vBlocks.erase(find_if(vBlocks.begin(), vBlocks.end(), [&](auto& b) {return b.get() == focused; }));
                    focused = nullptr;
                }
            }
            else if (const auto* txt = event->getIf<sf::Event::TextEntered>()) {
                if (focused) {
                    char c = static_cast<char>(txt->unicode);
                    if (c == 8 && !focused->userInput.empty()) focused->userInput.pop_back();
                    else if (c >= 32 && c <= 126) focused->userInput += c;
                    focused->text.setString(focused->userInput); focused->centerText();
                }
            }
            else if (event->is<sf::Event::MouseButtonPressed>()) {
                sf::Vector2i mPos = sf::Mouse::getPosition(window);
                float mx = (float)mPos.x, my = (float)mPos.y;
                const auto& ms = event->getIf<sf::Event::MouseButtonPressed>();

                if (ms && ms->button == sf::Mouse::Button::Left) {
                    bool consumed = false;

                    if (btns[0]->isMouseOver(mx, my)) { saveSchema(vBlocks, vConns); consumed = true; } // SAVE
                    else if (btns[1]->isMouseOver(mx, my)) { loadSchema(vBlocks, vConns, font); consumed = true; } // LOAD
                    else if (btns[2]->isMouseOver(mx, my)) { vBlocks.clear(); vConns.clear(); consumed = true; } // RESET
                    else if (btns[3]->isMouseOver(mx, my)) { menuOpen = !menuOpen; for (auto& m : menu) m->visible = menuOpen; consumed = true; }
                    else if (btns[4]->isMouseOver(mx, my)) { connMode = !connMode; connSrc = nullptr; consumed = true; }
                    else if (btns[5]->isMouseOver(mx, my)) { // STERGE
                        if (focused) {
                            vConns.erase(remove_if(vConns.begin(), vConns.end(), [&](auto& c) {return c->start == focused || c->end == focused; }), vConns.end());
                            vBlocks.erase(find_if(vBlocks.begin(), vBlocks.end(), [&](auto& b) {return b.get() == focused; }));
                            focused = nullptr;
                        }
                        consumed = true;
                    }
                    else if (btns[6]->isMouseOver(mx, my)) { // GENEREAZA COD
                        ConvertToBackend(vBlocks, vConns);
                        stringstream buffer; streambuf* old = cout.rdbuf(buffer.rdbuf());
                        afisareCodCPP(); 
                        cout.rdbuf(old);
                        ui[2]->setTextString(buffer.str());
                        consumed = true;
                    }
                    else if (btns[7]->isMouseOver(mx, my)) { // RULEAZA OUTPUT
                        ConvertToBackend(vBlocks, vConns);
                        stringstream buffer; streambuf* old = cout.rdbuf(buffer.rdbuf());
                        parcurgereShema(); 
                        cout.rdbuf(old);
                        ui[3]->setTextString(buffer.str());
                        consumed = true;
                    }
                    else if (btns[8]->isMouseOver(mx, my)) { exportToPng(vBlocks, vConns); consumed = true; }

                    if (!consumed && menuOpen) {
                        VisualBlockType types[] = { VisualBlockType::Start, VisualBlockType::Stop, VisualBlockType::Intrare, VisualBlockType::Iesire, VisualBlockType::Calcul, VisualBlockType::Decizie };
                        for (int i = 0; i < 6; i++) {
                            if (menu[i]->isMouseOver(mx, my)) {
                                vBlocks.push_back(make_unique<VisualBlock>(canvasRect.position.x + 50.f, canvasRect.position.y + 50.f, types[i], font));
                                menuOpen = false; for (auto& m : menu) m->visible = false; consumed = true;
                            }
                        }
                    }

                    if (!consumed) {
                        bool hitBlock = false;
                        for (auto& b : vBlocks) {
                            if (b->contains(mx, my)) {
                                hitBlock = true;
                                if (connMode) {
                                    if (!connSrc) { connSrc = b.get(); b->setHighlight(1); }
                                    else {
                                        if (connSrc != b.get()) {
                                            ConnectionType t = ConnectionType::Normal;
                                            if (connSrc->type == VisualBlockType::Decizie) {
                                                int c = 0; for (auto& cn : vConns) if (cn->start == connSrc) c++;
                                                if (c == 0) t = ConnectionType::TrueBranch; else if (c == 1) t = ConnectionType::FalseBranch;
                                            }
                                            vConns.push_back(make_unique<VisualConnection>(connSrc, b.get(), t, font));
                                        }
                                        connSrc->setHighlight(0); connSrc = nullptr;
                                    }
                                }
                                else {
                                    if (focused) focused->setHighlight(0);
                                    focused = b.get(); b->setHighlight(2);
                                    if (focused) { dragged = focused; dragOff = b->shape.getPosition() - sf::Vector2f({ mx,my }); }
                                }
                            }
                        }
                        if (!hitBlock) {
                            for (auto& c : vConns) if (c->contains(mx, my)) c->toggle(); // Click pe sageata
                            if (focused) focused->setHighlight(0); focused = nullptr;
                        }
                    }
                }
            }
            else if (event->is<sf::Event::MouseButtonReleased>()) dragged = nullptr;
            else if (const auto* wheel = event->getIf<sf::Event::MouseWheelScrolled>()) {
                sf::Vector2i mp = sf::Mouse::getPosition(window);
                if (ui[2]->isMouseOver((float)mp.x, (float)mp.y)) ui[2]->scroll(wheel->delta);
                if (ui[3]->isMouseOver((float)mp.x, (float)mp.y)) ui[3]->scroll(wheel->delta);
            }
        }

        sf::Vector2i mp = sf::Mouse::getPosition(window);
        float mx = (float)mp.x, my = (float)mp.y;

        for (auto& b : btns) b->updateHoverState(b->isMouseOver(mx, my));
        if (connMode) btns[4]->setFillColor(sf::Color(100, 255, 100));

        if (dragged) dragged->setPosition(mx + dragOff.x, my + dragOff.y);
        for (auto& c : vConns) c->update(vBlocks);

        window.clear(BG_COLOR);
        for (auto& p : ui) p->draw(window);
        for (auto& c : vConns) c->draw(window);
        for (auto& b : vBlocks) b->draw(window);
        for (auto& b : btns) b->draw(window);
        if (menuOpen) for (auto& m : menu) m->draw(window);
        window.display();
    }
    return 0;
}