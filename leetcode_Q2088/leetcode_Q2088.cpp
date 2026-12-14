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
	int countPyramids(vector<vector<int>>& grid) {
		const long long rows = size(grid);
		const long long cols = size(grid[0]);

		auto solve = [&](long long start_row, long long end_row, long long dir)->int {
			vector<vector<int>> dp(rows, vector<int>(cols, 0));
			for (int j = 0; j < cols; j++) {
				dp[start_row][j] = grid[start_row][j];
			}
			int total = 0;
			for (int i = start_row + dir; i != end_row; i += dir) {
				dp[i][0] = grid[i][0];
				dp[i][cols - 1] = grid[i][cols - 1];

				for (int j = 1; j < cols - 1; j++) {
					if (grid[i][j] != 0) {
						const int min_height = min(dp[i - dir][j - 1], min(dp[i - dir][j], dp[i - dir][j + 1]));
						dp[i][j] = min_height + 1;
						if (dp[i][j] > 1) {
							total += dp[i][j] - 1;
						}
					}
				}
			}
			return total;
			};
		const auto a = solve(0, rows, 1);
		const auto b = solve(rows - 1, -1, -1);
		return a + b;
	}
};
static void test(vector<vector<int>>&& grid) {
	cout << Solution().countPyramids(grid) << endl;
}
static void run() {
	test(get_matrix_int("[[0,1,1,0],[1,1,1,1]]"));
	test(get_matrix_int("[[1,1,1],[1,1,1]]"));
	test(get_matrix_int("[[1,1,1,1,0],[1,1,1,1,1],[1,1,1,1,1],[0,1,0,0,1]]"));
}
}

int main() {
	problem1::run();
	return 0;
}
