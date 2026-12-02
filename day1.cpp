#include <bits/stdc++.h> 

int main() {
    freopen("input.txt", "r", stdin);  
    freopen("output.txt", "w", stdout); 
    std::string line; 
    std::map<int, int> freq; 
    while (std::getline(std::cin, line)) {
        freq[std::stoi(line)] += 1; 
    }
    std::vector<std::pair<int,int>> container; 
    for (auto [key, val] : freq) {
        container.emplace_back(val, key); 
    }
    std::sort(container.rbegin(), container.rend()); 
    assert(container.size() >= 3); 
    std::cout << 1ll * container[0].second * container[1].second * container[2].second << '\n'; 

    std::sort(container.begin(), container.end()); 
    assert(container.size() >= 3); 
    std::cout << 1ll * container[0].second * container[1].second * container[2].second << '\n'; 
    return 0; 
}
