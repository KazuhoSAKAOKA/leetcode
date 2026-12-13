#include <iostream>
#include <vector>
#include <string>
#include <map>
#include <set>
#include <unordered_map>
#include <unordered_set>
#include <stack>
#include <queue>
#include <algorithm>
#include <numeric>
#include <numbers>
#include <cmath>
#include <climits>
#include <tuple>
#include <functional>
#include <bit>
#include <exception>
#include <bitset>
#include <optional>
#include <sstream>
#include "./../utility/leetcode_testcase_helper.h"
using namespace std;

namespace problem1 {
class Solution {
public:
	int longestGoodSubsequence(vector<int>& nums) {
        const int n = size(nums);
        return (n + 1) / 2;
	}
};
static void test(vector<int>&& nums) {
	cout << Solution().longestGoodSubsequence(nums) << endl;
}
static void run() {
	test(get_list_int("[5,20,11]"));
	test(get_list_int("[12,5,10,13,15,6]"));
}
}

namespace problem2 {
class Solution {
public:

    static long long get_digit_sum(int value) {
        if (value == 0) { return 0LL; }
        long long s = 0;
        while (value > 0) {
            s += (value % 10);
            value /= 10;
        }

        return s;
    }

    long long countPairs(vector<int>& nums, int d) {
        const long long n = size(nums);
        vector<long long> num_digits(n);

        long long ans = 0;
        map<long long, long long> dsum_map;
        for (long long i = 0; i < n; i++) {
            if (i - d >= 0) {
                dsum_map[num_digits[i - d]]++;
            }
            num_digits[i] = get_digit_sum(nums[i]);
            auto it = dsum_map.find(num_digits[i]);
            if (it != cend(dsum_map)) {
                ans += it->second;
            }
        }
        return ans;
    }
};
static void test(vector<int>&& nums, int d) {
    cout << Solution().countPairs(nums, d) << endl;
}
static void run() {
    test(get_list_int("[12,21,30,3]"), 1);
    test(get_list_int("[13,23,5,31]"), 2);
    test(get_list_int("[5]"), 1);
}
}

namespace problem3 {
class Solution {
    static unordered_set<int> eratosthenes(int n) {
        vector<bool> candidates(n + 1, true);
        candidates[0] = false;
        candidates[1] = false;
        const auto limit = sqrt(n);
        int current = 2;
        while (current <= limit) {
            if (candidates[current]) {
                for (int i = 2; i * current <= n; i++) {
                    candidates[i * current] = false;
                }
            }
            current++;
        }
        unordered_set<int> primes;
        for (int i = 2; i <= n; i++) {
            if (candidates[i]) {
                primes.insert(i);
            }
        }
        return primes;
    }

public:
    int longestGoodSubsequence(vector<int>& nums) {
        const auto n = size(nums);
        const auto [a, b] = minmax_element(cbegin(nums), cend(nums));
        const auto primes = eratosthenes(*b - *a);
        vector<int> dp(n);

        dp[0] = 1;
        int ans = 1;
        for (size_t i = 1; i < n; i++) {
            dp[i] = max(dp[i], 1);
            for (size_t j = 0; j < i; j++) {
                auto absdiff = abs(nums[i] - nums[j]);
                if (primes.count(absdiff) != 0) {
                    dp[i] = max(dp[i], dp[j] + 1);
                    ans = max(ans, dp[i]);
                }
            }
        }
        return ans;
    }
};
static void test(vector<int>&& nums) {
    cout << Solution().longestGoodSubsequence(nums) << endl;
}
static void run() {
    test(get_list_int("[6,9]"));
    test(get_list_int("[1,4,6,10]"));
    test(get_list_int("[1,4,10,9,6]"));
}
}

namespace problem4 {
class Solution {
public:
    template <typename T = long long>
    static T binary_search_meguru(T ok, T ng, std::function<bool(T)> check) {
        while (abs(ng - ok) > 1) {
            const auto mid = (ok + ng) / 2;
            if (check(mid)) {
                ok = mid;
            }
            else {
                ng = mid;
            }
        }
        return ok;
    }

    vector<int> balancedSplits(string s, vector<string>& queries) {
        const int n = size(s);
        vector<pair<int, int>> appears(26, { -1,-1 });
        for (int i = 0; i < n; i++) {
            auto index = s[i] - 'a';
            if (appears[index].first < 0) {
                appears[index].first = i;
            }
            appears[index].second = i;
        }
        const auto m = size(queries);
        vector<int> ans;
        ans.reserve(m);

        for (auto&& query : queries) {
            const auto s = static_cast<int>(query[0] - 'a');
            const auto e = static_cast<int>(query[1] - 'a');

            auto get_left_right = [&](int index)->pair<int, int> {
                int left = 0;
                int right = 0;
                for (int i = s; i <= e; i++) {
                    if (appears[i].first < 0) {
                    }
                    else {
                        if (appears[i].first == appears[i].second) {
                            if (index < appears[i].first) {
                                right++;
                            }
                            else {
                                left++;
                            }
                        }
                        else {
                            if (index < appears[i].first) {
                                right++;
                            }
                            else if (appears[i].second <= index) {
                                left++;
                            }
                        }
                    }
                }
                return { left,right };
                };

            auto check = [&](int index)->bool {
                const auto [l, r] = get_left_right(index);
                return r <= l;
                };

            int ok = n - 1;
            int ng = -1;
            const auto th = binary_search_meguru<int>(ok, ng, check);
            const auto [l, r] = get_left_right(th);
            if (l == r) {
                ans.push_back(th);
            }
            else {
                ans.push_back(-1);
            }
        }
        return ans;
    }
};
static void test(string&& s, vector<string>&& queries) {
    output(Solution().balancedSplits(s, queries));
}
static void run() {
    test("abcba", get_list_str(R"(["ac","aa","bb","yz"])"));
    test("aabbc", get_list_str(R"(["ac","ab","cc","dz"])"));
    test("ab", get_list_str(R"(["ab","aa","yz"])"));
}
}

int main() {
	//problem1::run();
	//problem2::run();
	//problem3::run();
	problem4::run();
	return 0;
}
