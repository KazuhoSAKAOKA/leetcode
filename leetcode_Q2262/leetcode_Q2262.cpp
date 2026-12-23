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
	long long appealSum(string s) {
		const auto n = size(s);
		vector<long long> final_appears(26, -1);

		long long ans = 0;

		for (long long i = 0; i < n; i++) {
			final_appears[s[i] - 'a'] = i;
			for (long long j = 0; j < 26; j++) {
				if (final_appears[j] >= 0) {
					ans += final_appears[j] + 1;
				}
			}
		}
		return ans;
	}
};
static void test(string&& s) {
	cout << Solution().appealSum(s) << endl;
}
static void run() {
	test("abbca");
	test("code");
}
}


int main() {
	problem1::run();
	return 0;
}
