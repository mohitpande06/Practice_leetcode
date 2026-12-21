class Solution {
public:
    bool possiblyEquals(string s1, string s2) {
        int n = static_cast<int>(s1.size());
        int m = static_cast<int>(s2.size());
        constexpr int OFFSET = 1000;

        // visited[i][j][diff + OFFSET] stores whether this state was already proven false.
        // Using a flat/compact memo table avoids heavy unordered_map hashing.
        static int memo[41][41][2001];
        int token = ++timer;

        auto dfs = [&](auto& self, int i, int j, int diff) -> bool {
            if (i == n && j == m) {
                return diff == 0;
            }

            int& state = memo[i][j][diff + OFFSET];
            if (state == token) {
                return false;
            }

            // 1. Expand digit run in s1 (adds to diff)
            if (i < n && isdigit(static_cast<unsigned char>(s1[i]))) {
                int num = 0;
                for (int k = i; k < n && k < i + 3 && isdigit(static_cast<unsigned char>(s1[k])); ++k) {
                    num = num * 10 + (s1[k] - '0');
                    if (self(self, k + 1, j, diff + num)) {
                        return true;
                    }
                }
            }

            // 2. Expand digit run in s2 (subtracts from diff)
            if (j < m && isdigit(static_cast<unsigned char>(s2[j]))) {
                int num = 0;
                for (int k = j; k < m && k < j + 3 && isdigit(static_cast<unsigned char>(s2[k])); ++k) {
                    num = num * 10 + (s2[k] - '0');
                    if (self(self, i, k + 1, diff - num)) {
                        return true;
                    }
                }
            }

            // 3. Match equal letters when aligned
            if (diff == 0 && i < n && j < m && s1[i] == s2[j]) {
                if (self(self, i + 1, j + 1, 0)) {
                    return true;
                }
            }

            // 4. Advance s1 letter against s2's remaining wildcard count
            if (diff < 0 && i < n && isalpha(static_cast<unsigned char>(s1[i]))) {
                if (self(self, i + 1, j, diff + 1)) {
                    return true;
                }
            }

            // 5. Advance s2 letter against s1's remaining wildcard count
            if (diff > 0 && j < m && isalpha(static_cast<unsigned char>(s2[j]))) {
                if (self(self, i, j + 1, diff - 1)) {
                    return true;
                }
            }

            state = token;
            return false;
        };

        return dfs(dfs, 0, 0, 0);
    }

private:
    inline static int timer = 0;
};