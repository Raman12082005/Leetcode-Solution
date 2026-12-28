
class Solution {
public:

    long long getCost(long long num, long long mask) {

        long long target = num;

        for (int bit = 31; bit >= 0; bit--) {

            if ((mask & (1LL << bit)) &&
                !(target & (1LL << bit))) {

                // Set this bit and clear all lower bits
                // to obtain the smallest valid number.
                target |= (1LL << bit);
                target &= ~((1LL << bit) - 1);

                // If target is now smaller than num,
                // we need to carry into a higher bit.
                if (target < num) {
                    target += (1LL << bit);
                }
            }
        }

        return target - num;
    }

    int maximumAND(vector<int>& nums, int k, int m) {

        long long ans = 0;

        for (int bit = 31; bit >= 0; bit--) {

            long long candidate = ans | (1LL << bit);

            vector<long long> costs;

            for (int num : nums) {
                costs.push_back(getCost(num, candidate));
            }

            sort(costs.begin(), costs.end());

            long long total = 0;

            for (int i = 0; i < m; i++) {
                total += costs[i];

                if (total > k) break;
            }

            if (total <= k) {
                ans = candidate;
            }
        }

        return (int)ans;
    }
};
