#include <algorithm>
#include <vector>

using namespace std;

class Solution {
public:
    int longestArithmetic(vector<int>& nums) {
        int n = static_cast<int>(nums.size());
        if (n <= 2) return n;

        // endLen[i]: longest arithmetic subarray ending at index i
        // endDiff[i]: common difference of that subarray (valid when endLen[i] >= 2)
        vector<int> endLen(n, 1);
        vector<long long> endDiff(n, 0);
        endLen[0] = 1;
        endLen[1] = 2;
        endDiff[1] = static_cast<long long>(nums[1]) - nums[0];

        int ans = 2;
        for (int i = 2; i < n; ++i) {
            long long d = static_cast<long long>(nums[i]) - nums[i - 1];
            if (d == endDiff[i - 1]) {
                endLen[i] = endLen[i - 1] + 1;
            } else {
                endLen[i] = 2;
            }
            endDiff[i] = d;
            ans = max(ans, endLen[i]);
        }

        // startLen[i]: longest arithmetic subarray starting at index i
        // startDiff[i]: common difference of that subarray (valid when startLen[i] >= 2)
        vector<int> startLen(n, 1);
        vector<long long> startDiff(n, 0);
        startLen[n - 1] = 1;
        startLen[n - 2] = 2;
        startDiff[n - 2] = static_cast<long long>(nums[n - 1]) - nums[n - 2];
        ans = max(ans, startLen[n - 2]);

        for (int i = n - 3; i >= 0; --i) {
            long long d = static_cast<long long>(nums[i + 1]) - nums[i];
            if (d == startDiff[i + 1]) {
                startLen[i] = startLen[i + 1] + 1;
            } else {
                startLen[i] = 2;
            }
            startDiff[i] = d;
            ans = max(ans, startLen[i]);
        }

        for (int i = 0; i < n; ++i) {
            // Change nums[i] to extend the arithmetic subarray ending at i - 1
            if (i > 0) {
                ans = max(ans, endLen[i - 1] + 1);
            }
            // Change nums[i] to extend the arithmetic subarray starting at i + 1
            if (i + 1 < n) {
                ans = max(ans, startLen[i + 1] + 1);
            }
            // Change nums[i] to bridge a subarray ending at i - 1 and one starting at i + 1
            if (i > 0 && i + 1 < n) {
                long long span = static_cast<long long>(nums[i + 1]) - nums[i - 1];
                if (span % 2 == 0) {
                    long long d = span / 2;
                    int leftCount = 1;
                    if (i - 1 >= 1) {
                        long long prevDiff = static_cast<long long>(nums[i - 1]) - nums[i - 2];
                        if (prevDiff == d) {
                            // endLen[i - 1] already has common difference d ending at i - 1
                            leftCount = endLen[i - 1];
                        } else {
                            // nums[i - 1] can still pair with nums[i - 1] - d if needed,
                            // or start a fresh segment of length 1 at i - 1 with step d
                            leftCount = 1;
                        }
                    }

                    int rightCount = 1;
                    if (i + 1 + 1 < n) {
                        long long nextDiff = static_cast<long long>(nums[i + 2]) - nums[i + 1];
                        if (nextDiff == d) {
                            rightCount = startLen[i + 1];
                        } else {
                            rightCount = 1;
                        }
                    }

                    ans = max(ans, leftCount + 1 + rightCount);
                }
            }
        }

        return ans;
    }
};