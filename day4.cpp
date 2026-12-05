#include <bits/stdc++.h> 

std::vector<std::string> barcodes; 

int minimumInstructions(const std::string& barcode) {
    const int N = barcode.size(); 
    int len = 1; 
    for (; len <= N; len++) {
        bool ok = true; 
        std::string prefix = barcode.substr(0, len); 
        for (int i = len; i < N && ok; i += len) {
            for (int j = 0; j < len && i + j < N && ok; j++) {
                if (prefix[j] == '?') 
                    prefix[j] = barcode[i + j];
                ok &= (prefix[j] == '?') || (barcode[i + j] == '?') || (prefix[j] == barcode[i + j]); 
            }
        }
        if (ok) break; 
    }
    return len; 
}

int main() {
    freopen("input.txt", "r", stdin); 
    freopen("output.txt", "w", stdout); 

    std::string line; 
    std::string oneline; 
    while (std::getline(std::cin, line)) {
        barcodes.push_back(line);      
        oneline += line; 
    }

    int ans = 0; 
    for (const std::string& barcode : barcodes)
        ans += minimumInstructions(barcode); 
    std::cout << ans << '\n'; 
    std::cout << minimumInstructions(oneline) << '\n'; 

    return 0; 
}
