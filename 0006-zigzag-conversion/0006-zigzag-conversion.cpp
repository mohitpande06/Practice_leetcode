class Solution {
public:
    string convert(string s, int numRows) {
        if (numRows <= 1 || numRows >= s.length()) {
            return s;
        }
        vector<string> rows(numRows);
        int currentRow = 0;
        bool goingDown = false;

        for (char c : s) {
            rows[currentRow] += c;
            
            // Reverse direction when hitting the top or bottom boundary
            if (currentRow == 0 || currentRow == numRows - 1) {
                goingDown = !goingDown;
            }
            
            currentRow += goingDown ? 1 : -1;
        }
        string result;
        result.reserve(s.length()); // Pre-allocate memory to avoid reallocations
        for (const string& row : rows) {
            result += row;
        }

        return result;

    }
};