class Solution {
public:
    int countPyramids(vector<vector<int>>& grid) {
        int rows = grid.size();
        int cols = grid[0].size();
        int totalPyramids = 0;

        vector<vector<int>> dp(rows, vector<int>(cols, 0));

        for (int j = 0; j < cols; j++) {
            dp[rows - 1][j] = grid[rows - 1][j];
        }

        for (int i = rows - 2; i >= 0; i--) {
            for (int j = 0; j < cols; j++) {
                if (grid[i][j] == 1 && j > 0 && j < cols - 1) {
                    int bottomLeft = dp[i + 1][j - 1];
                    int bottomMid = dp[i + 1][j];
                    int bottomRight = dp[i + 1][j + 1];

                    int smallest = min(bottomLeft, min(bottomMid, bottomRight));
                    dp[i][j] = 1 + smallest;

                    if (dp[i][j] > 1) {
                        totalPyramids = totalPyramids + (dp[i][j] - 1);
                    }
                } else {
                    dp[i][j] = grid[i][j];
                }
            }
        }

        vector<vector<int>> invDp(rows, vector<int>(cols, 0));

        for (int j = 0; j < cols; j++) {
            invDp[0][j] = grid[0][j];
        }

        for (int i = 1; i < rows; i++) {
            for (int j = 0; j < cols; j++) {
                if (grid[i][j] == 1 && j > 0 && j < cols - 1) {
                    int topLeft = invDp[i - 1][j - 1];
                    int topMid = invDp[i - 1][j];
                    int topRight = invDp[i - 1][j + 1];

                    int smallest = min(topLeft, min(topMid, topRight));
                    invDp[i][j] = 1 + smallest;

                    if (invDp[i][j] > 1) {
                        totalPyramids = totalPyramids + (invDp[i][j] - 1);
                    }
                } else {
                    invDp[i][j] = grid[i][j];
                }
            }
        }

        return totalPyramids;
    }
};