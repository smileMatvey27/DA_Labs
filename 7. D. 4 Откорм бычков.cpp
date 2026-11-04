#include <iostream>
#include <vector>
#include <string>
#include <algorithm>
#include <numeric>
#include <cstdlib>

bool try_add(std::vector<long long> vec,
             std::vector<std::vector<long long>>& basis,
             std::vector<int>& pivot,
             int N) {
    for (size_t i = 0; i < basis.size(); ++i) {
        int p = pivot[i];
        if (vec[p] != 0) {
            long long g = std::gcd(std::abs(vec[p]), std::abs(basis[i][p]));
            long long mul_vec   = basis[i][p] / g;
            long long mul_basis = vec[p] / g;
            for (int j = 0; j < N; ++j) {
                vec[j] = vec[j] * mul_vec - basis[i][j] * mul_basis;
            }
        }
    }
    int lead = -1;
    for (int j = 0; j < N; ++j) {
        if (vec[j] != 0) { lead = j; break; }
    }
    if (lead == -1) return false;

    long long g = 0;
    for (long long x : vec) g = std::gcd(g, std::abs(x));
    if (g > 1) for (long long& x : vec) x /= g;

    basis.push_back(vec);
    pivot.push_back(lead);
    return true;
}

int main(){
    int n, m;
    std::cin >> m >> n;

    struct Addition {
    std::vector<long long> a;
    long long price;
    int id;
    };

    std::vector<Addition> additions(m);
    for(int i=0; i < m; i++){
        additions[i].a.resize(n);
        for(int j=0; j < n; j++){
            std::cin >> additions[i].a[j];
        }
        std::cin >> additions[i].price;
        additions[i].id = i + 1;
    }

    std::sort(additions.begin(), additions.end(),
                [](const Addition& x, const Addition& y) {
                    return x.price < y.price;
                });

    std::vector<std::vector<long long>> basis;
    std::vector<int> pivot;
    std::vector<int> chosen;

    for (auto& add : additions) {
            if (try_add(add.a, basis, pivot, n)) {
                chosen.push_back(add.id);
                if ((int)basis.size() == n) break;
            }
        }

    if ((int)basis.size() < n) {
        std::cout << -1 << "\n";
    } else {
        std::sort(chosen.begin(), chosen.end());
        for (int id : chosen) std::cout << id << " ";
        std::cout << "\n";
    }

    return 0;
}