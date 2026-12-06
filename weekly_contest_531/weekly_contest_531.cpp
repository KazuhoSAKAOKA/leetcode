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
		vector<int> simulateArray(vector<int>& nums, int k) {
			const auto n = size(nums);
			vector<int> before(nums);
			for (int i = 0; i < k; i++) {
				vector<int> current(n);
				for (int i = 0; i < n; i++) {
					current[i] = before[i];
					if (i > 0 && before[i] > before[i - 1]) {
						current[i]++;
					}
					if (i < n - 1 && before[i] <= before[i + 1]) {
						current[i]--;
					}
				}

				swap(current, before);
			}
			return before;
		}
	};
	static void test(vector<int>&& nums, int k) {
		output(Solution().simulateArray(nums, k));
	}
	static void run() {
		test(get_list_int("[93,93]"), 3);
		test(get_list_int("[3,1,2,4,2]"), 1);
		test(get_list_int("[1,1,2,2]"), 2);
		//test(get_list_int(""), 1);
	}
}

namespace problem2 {
class Solution {
public:
	static int dj(vector<vector<int>>& grid, vector<int>& target) {
		const auto n = size(grid);
		const auto m = size(grid[0]);
		const auto N = n * m;

		auto djikstra = [&](int sy, int sx)->int {
			std::vector<int> costs(N, numeric_limits<int>::max());
			struct point {
				int cost;
				size_t pos;
				bool operator > (const point& other) const {
					return cost > other.cost;
				}
			};
			const vector<pair<int, int>> dirs{
				{ -1,0 },{ 0, 1 },{ 1, 0 },{ 0, -1 },
			};
			const size_t target_index = target[0] * m + target[1];

			priority_queue<point, std::vector<point>, std::greater<point>> p_queue;
			p_queue.push(point{ 1, sy * m + sx });
			costs[sy * m + sx] = 1;
			while (!p_queue.empty()) {
				const auto [current_cost, current] = p_queue.top();
				p_queue.pop();
				if (costs[current] < current_cost) { continue; }
				if (current == target_index) {
					return current_cost;
				}
				const auto cy = current / m;
				const auto cx = current % m;

				for (int i = 0; i < 4; i++) {
					const auto [dy, dx] = dirs[i];
					const auto bit = 1 << i;
					if ((grid[cy][cx] & bit) != 0) {
						const auto ny = cy + dy;
						const auto nx = cx + dx;
						const auto nindex = ny * m + nx;
						if ((0 <= ny) && (ny < n) && (0 <= nx) && (nx < m) && costs[nindex] > 1 + current_cost) {
							costs[nindex] = 1 + current_cost;
							p_queue.push({ costs[nindex], nindex });
						}
					}
				}
			}
			return -1;
			};

		int ans = INT_MAX;
		for (int i = 0; i < n; i++) {
			if (grid[i][0] & (1 << 3)) {
				const auto v = djikstra(i, 0);
				if (v > 0) {
					ans = min(ans, v);
				}
			}
			if (grid[i][m - 1] & (1 << 1)) {
				const auto v = djikstra(i, m - 1);
				if (v > 0) {
					ans = min(ans, v);
				}
			}
		}
		for (int j = 0; j < m; j++) {
			if (grid[0][j] & (1 << 0)) {
				const auto v = djikstra(0, j);
				if (v > 0) {
					ans = min(ans, v);
				}
			}
			if (grid[n - 1][j] & (1 << 2)) {
				const auto v = djikstra(n - 1, j);
				if (v > 0) {
					ans = min(ans, v);
				}
			}
		}
		if (ans != INT_MAX) {
			return ans;
		}
		return -1;

	}

	int minStepsToTarget(vector<vector<int>>& grid, vector<int>& target) {
		const auto n = size(grid);
		const auto m = size(grid[0]);
		const auto N = n * m;
		vector<vector<bool>> visited(n, vector<bool>(m));

		queue<pair<int, int>> q;
		for (int i = 0; i < n; i++) {
			if (grid[i][0] & (1 << 3)) {
				if (!visited[i][0]) {
					q.push({ i * m + 0,1 });
					visited[i][0] = true;
				}
			}
			if (grid[i][m - 1] & (1 << 1)) {
				if (!visited[i][m - 1]) {
					q.push({ i * m + m - 1,1 });
					visited[i][m - 1] = true;
				}
			}
		}
		for (int j = 0; j < m; j++) {
			if (grid[0][j] & (1 << 0)) {
				if (!visited[0][j]) {
					q.push({ 0 * m + j,1 });
					visited[0][j] = true;
				}
			}
			if (grid[n - 1][j] & (1 << 2)) {
				if (!visited[n - 1][j]) {
					q.push({ (n - 1) * m + j,1 });
					visited[n - 1][j] = true;
				}
			}
		}
		const size_t target_index = target[0] * m + target[1];
		const vector<pair<int, int>> dirs{
			{ -1,0 },{ 0, 1 },{ 1, 0 },{ 0, -1 },
		};

		while (!q.empty()) {
			const auto [current, cost] = q.front();
			q.pop();
			if (current == target_index) {
				return cost;
			}
			const auto cy = current / m;
			const auto cx = current % m;

			for (int i = 0; i < 4; i++) {
				const auto [dy, dx] = dirs[i];
				const auto bit = 1 << i;
				if ((grid[cy][cx] & bit) != 0) {
					const auto ny = cy + dy;
					const auto nx = cx + dx;
					const auto nindex = ny * m + nx;
					if ((0 <= ny) && (ny < n) && (0 <= nx) && (nx < m) && !visited[ny][nx]) {
						visited[ny][nx] = true;
						q.push({ nindex, cost + 1 });
					}
				}
			}
		}
		return -1;
	}
};
static void test(vector<vector<int>>&& grid, vector<int>&& target) {
	cout << Solution().minStepsToTarget(grid, target) << endl;
}
static void run() {
	test(get_matrix_int("[[8,6],[6,9]]"), get_list_int("[0,1]"));
	test(get_matrix_int("[[3,12,0],[0,3,8]]"), get_list_int("[1,2]"));
	test(get_matrix_int("[[6,12],[3,9]]"), get_list_int("[1,1]"));
	test(get_matrix_int("[[1]]"), get_list_int("[0,0]"));
}
}

namespace problem3 {
class Solution {
public:


	struct union_find {

		std::vector<size_t> parents_;
		std::vector<size_t> sizes_;

		union_find(size_t n) : parents_(n, 0), sizes_(n, 1) {
			for (size_t i = 0; i < n; i++) {
				parents_[i] = i;
			}
		}

		size_t root(size_t x) {
			if (x == parents_[x]) { return x; }
			parents_[x] = root(parents_[x]);
			return parents_[x];
		}

		bool same(size_t x, size_t y) {
			return root(x) == root(y);
		}

		void unite(size_t x, size_t y) {
			const auto rootx = root(x);
			const auto rooty = root(y);
			if (rootx == rooty) { return; }
			if (sizes_[rootx] < sizes_[rooty]) {
				parents_[rootx] = rooty;
				sizes_[rooty] += sizes_[rootx];
			}
			else {
				parents_[rooty] = rootx;
				sizes_[rootx] += sizes_[rooty];
			}
		}

		size_t size(size_t x) {
			return sizes_[root(x)];
		}

		bool is_root(size_t x) {
			return root(x) == x;
		}
	};
	int minOperations(vector<int>& nums) {
		const auto n = size(nums);
		const auto m = n / 2;
		map<int, int> vals_map;
		union_find uf(n);

		auto get_or_reg_key = [&](int val)-> size_t {
			auto it = vals_map.find(val);
			size_t key;
			if (it == cend(vals_map)) {
				key = size(vals_map);
				vals_map.insert({ val, key });
			}
			else {
				key = it->second;
			}
			return key;
			};

		for (size_t i = 0; i < m; i++) {
			if (nums[i] != nums[n - i - 1]) {
				const auto key1 = get_or_reg_key(nums[i]);
				const auto key2 = get_or_reg_key(nums[n - i - 1]);
				uf.unite(key1, key2);
			}
		}
		int ans = 0;
		for (size_t i = 0; i < size(vals_map); i++) {
			if (uf.is_root(i)) {
				ans += static_cast<int>(uf.size(i) - 1);
			}
		}
		return ans;
	}
};
static void test(vector<int>&& nums) {
	cout << Solution().minOperations(nums) << endl;
}
static void run() {
	test(get_list_int("[1,2,3,3,1,4]"));
	test(get_list_int("[1,2,3,4,5]"));
	test(get_list_int("[3,4,3]"));
}
}

namespace problem4 {
class Solution {
public:

	static string convert(const vector<int>& nums) {
		string s;
		for (auto&& d : nums) {
			s.push_back(static_cast<char>(d + '0'));
		}
		return s;
	}

	static string reverse_pre(const string& source, int index) {
		string cp(source);
		reverse(begin(cp), next(begin(cp), index));
		return cp;
	}

	int sortArray(vector<int>& nums, vector<int>& pre, vector<int>& cost) {
		const int n = size(nums);
		
		string start_value(convert(nums));
		map<string, int> cost_map;
		cost_map.insert({ start_value, 0 });
		string target;
		for (int i = 0; i < n; i++) {
			target.push_back(static_cast<char>('0' + i));
		}
		struct point {
			int cost;
			string value;
			bool operator > (const point& other) const {
				return cost > other.cost;
			}
		};
		priority_queue<point, std::vector<point>, std::greater<point>> p_queue;
		p_queue.push(point{ 0, start_value });
		while (!p_queue.empty()) {
			auto [cur_cost, value] = p_queue.top();
			p_queue.pop();
			if (cost_map[value] < cur_cost) { continue; }
			if (value == target) {
				return cur_cost;
			}
			for (int i = 0; i < size(pre); i++) {
				auto rev = reverse_pre(value, pre[i]);
				auto it = cost_map.find(rev);
				if (it == cend(cost_map)) {
					cost_map.insert({ rev, cost[i] + cur_cost });
					p_queue.push({ cost[i] + cur_cost , rev});
				}
				else if (it->second > cost[i] + cur_cost) {
					it->second = cost[i] + cur_cost;
					p_queue.push({ cost[i] + cur_cost , rev });
				}
			}
		}
		return -1;
	}
};
static void test(vector<int>&& nums, vector<int>&& pre, vector<int>&& cost) {
	cout << Solution().sortArray(nums, pre, cost) << endl;
}
static void run() {
	test(get_list_int("[3,2,0,1]"), get_list_int("[2,3,4]"), get_list_int("[2,3,7]"));
	test(get_list_int("[2,1,0]"), get_list_int("[2,1]"), get_list_int("[5,8]"));
	test(get_list_int("[0,1,3,2]"), get_list_int("[2,3,4]"), get_list_int("[1,1,9]"));
}
}

int main() {
	//problem1::run();
	//problem2::run();
	//problem3::run();
	problem4::run();
	return 0;
}
