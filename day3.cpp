#include <bits/stdc++.h> 

int N, M; 
std::vector<std::string> grid; 
std::vector<std::pair<int,int>> trees; 

int main() {
    freopen("input.txt", "r", stdin);
    freopen("output.txt", "w", stdout);
    std::string line; 
    while (std::getline(std::cin, line))
        grid.push_back(line); 
    N = grid.size(); 
    M = grid[0].size(); 
    for (int i = 0; i < N; i++) 
        for (int j = 0; j < M; j++) 
            if (grid[i][j] == '#') 
                trees.emplace_back(i, j); 
    long long ans1 = 0, ans2 = 0; 
    for (auto [i1, j1] : trees) {
        for (auto [i2, j2] : trees) {
            int a = i2 - i1; 
            int b = j2 - j1; 
            if (a * a + b * b == 0) continue; 
            int i3 = i2 + b, j3 = j2 - a; 
            int i4 = i3 - a, j4 = j3 - b; 
            std::vector<int> is = {i1, i2, i3, i4}; 
            std::vector<int> js = {j1, j2, j3, j4}; 
            bool ok = true; 
            for (int i : is) 
                ok &= (i >= 0 && i < N); 
            for (int j : js) 
                ok &= (j >= 0 && j < M); 
            if (!ok) continue; 
            for (int k = 0; k < 4; k++)
                ok &= (grid[ is[k] ][ js[k] ] == '#'); 
            if (!ok) continue; 
            ans2 += 1;  
            if (a == 0 || b == 0) ans1 += 1; 
        }
    }
    assert(ans1 % 4 == 0); 
    assert(ans2 % 4 == 0); 
    std::cout << ans1 / 4 << '\n'; 
    std::cout << ans2 / 4 << '\n'; 
    return 0; 
}
