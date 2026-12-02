#include <iostream>
#include <vector>
#include <string>
#include <sstream>

using namespace std;

const long long MOD = 1e9 + 7;
const long long BASE = 31;

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);

    string mode;
    if (!(cin >> mode)) return 0;

    if (mode == "compress") {
        string s;
        if (!(cin >> s)) return 0;

        int n = s.size();
        vector<long long> h(n + 1, 0), p(n + 1, 1);
        for (int i = 0; i < n; i++) {
            h[i + 1] = (h[i] * BASE + (s[i] - 'a' + 1)) % MOD;
            p[i + 1] = (p[i] * BASE) % MOD;
        }

        auto get_hash = [&](int l, int r) {
            long long res = (h[r] - h[l] * p[r - l]) % MOD;
            return res < 0 ? res + MOD : res;
        };

        int pos = 0;
        while (pos < n) {
            int best_offset = 0, best_len = 0;

            int low = 1, high = n - pos;
            while (low <= high) {
                int mid = (low + high) / 2;
                long long target = get_hash(pos, pos + mid);
                int found_start = -1;

                for (int start = pos - 1; start >= 0; start--) {
                    if (get_hash(start, start + mid) == target) {
                        found_start = start;
                        break;
                    }
                }

                if (found_start != -1) {
                    best_len = mid;
                    best_offset = pos - found_start;
                    low = mid + 1;
                } else {
                    high = mid - 1;
                }
            }

            if (pos + best_len < n) {
                cout << best_offset << " " << best_len << " " << s[pos + best_len] << "\n";
            } else {
                cout << best_offset << " " << best_len << "\n";
            }
            pos += best_len + 1;
        }
    } 
    else if (mode == "decompress") {
        string res = "", line;
        getline(cin, line);
        while (getline(cin, line)) {
            if (line.empty()) continue;
            istringstream iss(line);
            int offset, len;
            char ch;
            if (!(iss >> offset >> len)) continue;
            int start = (int)res.size() - offset;
            for (int i = 0; i < len; i++) res += res[start + i];
            if (iss >> ch) res += ch;
        }
        cout << res << "\n";
    }

    return 0;
}