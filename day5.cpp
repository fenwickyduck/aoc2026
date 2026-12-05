#include <bits/stdc++.h> 

enum class Op {
    Append, 
    Multiply, 
    Divide, 
    Substitute, 
    Octal, 
    Backspace 
}; 

struct Button {
    std::optional<int> num1, num2;; 
    Op op; 
    Button() : num1(1), num2(std::nullopt), op(Op::Multiply) { } // identity
    Button(std::optional<int> num1, std::optional<int> num2, Op op) 
        : num1(num1), num2(num2), op(op) { } 
}; 

int append(int state, Button b) {
    assert(b.num1); 
    int num = *b.num1; 
    if (state == 0) return num;  
    return 10 * state + num;  
}

int multiply(int state, Button b) {
    assert(b.num1); 
    int num = *b.num1; 
    return state * num; 
}

int divide(int state, Button b) {
    assert(b.num1); 
    int num = *b.num1; 
    assert(num > 0); 
    return state / num; 
}

int substitute(int state, Button b) {
    assert(b.num1 && b.num2); 
    char A = *b.num1 + '0'; 
    char B = *b.num2 + '0'; 
    std::string stateString = std::to_string(state); 
    for (char &c : stateString) 
        if (c == A) c = B; 
    return std::stoi(stateString); 
}

int octal(int state, Button b) {
    if (state == 0) return 0; 
    std::string ans = ""; 
    while (state > 0) {
       int remainder = state % 8; 
       ans += (char)(remainder + '0'); 
       state /= 8; 
    }
    std::reverse(ans.begin(), ans.end()); 
    return std::stoi(ans); 
}

int backspace(int state, Button b) {
    return state / 10;  
}


std::array<std::function<int(int, Button)>, 6> operations = {
    append, 
    multiply, 
    divide,
    substitute,
    octal, 
    backspace 
}; 

int apply(int state, Button b) {
    int opNum = static_cast<int>(b.op); 
    return operations[opNum](state, b); 
}

std::vector<Button> buttons; 

void parse_string() {
    std::string line; 
    std::getline(std::cin, line); 
    while (!line.empty()) {
        assert(line[0] == '['); 
        int closingParens = line.find(']'); 
        std::string token = line.substr(1, closingParens - 1); 
        if (token == "bksp") {
            buttons.emplace_back(std::nullopt, std::nullopt, Op::Backspace); 
        } else if (token == "oct") {
            buttons.emplace_back(std::nullopt, std::nullopt, Op::Octal); 
        } else if (token[0] == '*') {
            int num = std::stoi(token.substr(1, token.size() - 1)); 
            buttons.emplace_back(num, std::nullopt, Op::Multiply); 
        } else if (token[0] == '/') {
            int num = std::stoi(token.substr(1, token.size() - 1)); 
            buttons.emplace_back(num, std::nullopt, Op::Divide); 
        } else if (token[1] == '-') {
            int A = token[0] - '0'; 
            int B = token[3] - '0'; 
            buttons.emplace_back(A, B, Op::Substitute); 
        } else {
            int num = std::stoi(token); 
            buttons.emplace_back(num, std::nullopt, Op::Append); 
        }
        if (closingParens + 2 < line.size()) 
            line = line.substr(closingParens + 2, line.size() - closingParens - 2); 
        else 
            line = ""; 
    }
}

void part1() {
    buttons.emplace_back(); // adds the identity 
    std::set<int> reachable; 
    for (auto& firstButton : buttons) {
        for (auto& secondButton : buttons) {
            for (auto& thirdButton : buttons) {
                int state = 0; 
                state = apply(state, firstButton); 
                state = apply(state, secondButton); 
                state = apply(state, thirdButton); 
                reachable.insert(state); 
            }
        }
    }

    long long sum = 0; 
    for (int i : reachable) 
        sum += i; 
    std::cout << sum << '\n'; 
    buttons.pop_back(); // remove the identity 
}

void part2() {
    std::set<int> reachable; 
    std::queue<int> Q; 
    Q.push(0); 
    reachable.insert(0); 
    while (!Q.empty()) {
        int state = Q.front(); Q.pop();
        for (auto &b : buttons) {
            int newState = apply(state, b); 
            if (newState > 9999) continue; 
            if (reachable.count(newState)) continue; 
            Q.push(newState); 
            reachable.insert(newState); 
        }
    }
    long long sum = 0; 
    for (int i : reachable) 
        sum += i; 
    std::cout << sum << '\n'; 
}

int main() {
    freopen("input.txt", "r", stdin); 
    freopen("output.txt", "w", stdout);
    parse_string();
    part1();  
    part2(); 
    return 0; 
}
