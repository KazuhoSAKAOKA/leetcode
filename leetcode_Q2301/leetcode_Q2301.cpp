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
    bool matchReplacement(string s, string sub, vector<vector<char>>& mappings) {
		const auto n = size(s);
		const auto m = size(sub);
		if (n < m) { return false; }

		unordered_map<char, unordered_set<char>> mapping_map;

		for (auto&& mp : mappings) {
			mapping_map[mp[0]].insert(mp[1]);
		}

		auto eq = [&](size_t index)->bool {
			for (size_t i = 0; i < m; i++) {
				if (s[i + index] != sub[i]) {
					auto it = mapping_map.find(sub[i]);
					if (it == cend(mapping_map)) {
						return false;
					}
					if (it->second.count(s[i + index]) == 0) {
						return false;
					}
				}
			}
			return true;
			};

		for (size_t i = 0; i < n - m + 1; i++) {
			if (eq(i)) {
				return true;
			}
		}
		return false;
    }
};
static void test(string&& s, string&& sub, vector<vector<char>>&& mappings) {
	cout << Solution().matchReplacement(s, sub, mappings) << endl;
}
static void run() {
	test("fool3e7bar", "leet", get_matrix_char(R"([["e","3"],["t","7"],["t","8"]])"));
	test("fooleetbar", "f00l", get_matrix_char(R"([["o","0"]])"));
	test("Fool33tbaR", "leetd", get_matrix_char(R"([["e","3"],["t","7"],["t","8"],["d","b"],["p","b"]])"));
}
}

int main() {
	problem1::run();
	return 0;
}
