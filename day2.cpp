#include <bits/stdc++.h>

const int N = 6; 
const std::string waypoints = "roygbv"; 

int travelDistance(const std::string& instruction) {
    int pos = 0; 
    for (char c : instruction) {
        pos += 1; 
        while (waypoints[pos % N] != c) pos += 1; 
    }
    return pos; 
}

std::string makeTravelLonger(const std::string& instruction) {
    std::map<char,int> freq; 
    for (char c : instruction) 
        freq[c] += 1; 
    int curIdx = 0; 
    std::string ans = ""; 
    while (!freq.empty()) {
        bool added = false; 
        for (int i = curIdx; i >= 0 && !added; i--) {
            char considered = waypoints[i]; 
            if (freq.count(considered)) {
                ans += considered; 
                added = true; 
                freq[considered] -= 1; 
                if (freq[considered] == 0) freq.erase(considered); 
                curIdx = i; 
            }
        }
        if (added) continue; 
        for (int i = N - 1; i > curIdx && !added; i--) {
            char considered = waypoints[i]; 
            if (freq.count(considered)) {
                ans += considered; 
                added = true; 
                freq[considered] -= 1; 
                if (freq[considered] == 0) freq.erase(considered); 
                curIdx = i; 
            }
        }
        assert(added); 
    }
    return ans; 
}

int main() {
    freopen("input.txt", "r", stdin);
    freopen("output.txt", "w", stdout);
    std::string instruction;
    std::cin >> instruction; 

    std::cout << travelDistance(instruction) << '\n'; 

    std::string newInstruction = makeTravelLonger(instruction); 
    std::cout << travelDistance(newInstruction) << '\n'; 
    return 0;
}
