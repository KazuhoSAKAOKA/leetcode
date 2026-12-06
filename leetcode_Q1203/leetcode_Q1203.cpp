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

	static vector<int> topological_sort(vector<vector<int>>& G) {
		const auto n = size(G);
		// トポロジカルソートを記録する配列
		vector<int> sorted_vertices;

		vector<int> indegree(n, 0);
		for (size_t i = 0; i < n; i++) {
			for (auto&& dest : G[i]) {
				indegree[dest]++;
			}
		}

		// 入次数が0の頂点を発見したら、処理待ち頂点としてキューに追加する
		queue<int> que;
		for (int i = 0; i < n; i++) {
			if (indegree[i] == 0) {
				que.push(i);
			}
		}

		// キューが空になるまで、操作1~3を繰り返す
		while (!que.empty()) {
			// キューの先頭の頂点を取り出す
			int v = que.front();
			que.pop();

			// その頂点と隣接している頂点の入次数を減らし、0になればキューに追加
			for (int i = 0; i < G[v].size(); i++) {
				int u = G[v][i];
				indegree[u] -= 1;
				if (indegree[u] == 0) {
					que.push(u);
				}
			}
			// 頂点vを配列の末尾に追加する 
			sorted_vertices.push_back(v);
		}

		if (size(sorted_vertices) != n) {
			return {};
		}

		// トポロジカルソートを返す
		return sorted_vertices;
	}

    vector<int> sortItems(int n, int m, vector<int>& group, vector<vector<int>>& beforeItems) {
		map<int, int> independ_map;
		int max_group = 0;
		for (int i = 0; i < n; i++) {
			if (group[i] < 0) {
				independ_map.insert({ i, static_cast<int>(size(independ_map)) });
			}
			else {
				max_group = max(max_group, group[i]);
			}
		}
		// index->graph_node
		map<int, vector<int>> group_member_map;
		vector<int> graph_map(n);
		for (int i = 0; i < n; i++) {
			if (group[i] < 0) {
				graph_map[i] = independ_map[i] + max_group + 1;
			}
			else {
				graph_map[i] = group[i];
			}
			group_member_map[graph_map[i]].push_back(i);
		}

		map<int, vector<pair<int, int>>> group_in_order_map;

		const int gn = size(graph_map);
		vector<vector<int>> graph(gn);
		for (int i = 0; i < n; i++) {
			const auto to = i;
			auto to_node = graph_map[to];
			for (auto&& from : beforeItems[i]) {
				auto from_node = graph_map[from];
				if (from_node != to_node) {
					graph[from_node].push_back(to_node);
				}
				else {
					group_in_order_map[from_node].push_back({ from, to });
				}
			}
		}

		const auto sorted = topological_sort(graph);
		if (sorted.empty()) {
			return {};
		}

		vector<int> ans;
		for (auto&& group_id : sorted) {
			const auto& members = group_member_map[group_id];
			auto it = group_in_order_map.find(group_id);
			if (it == cend(group_in_order_map)) {
				for (auto&& u : members) {
					ans.push_back(u);
				}
			}
			else {
				const auto cur_n = size(members);
				map<int, int> rev_map;
				for (int i = 0; i < cur_n; i++) {
					rev_map.insert({ members[i], i });
				}
				vector<vector<int>> cur_graph(cur_n);
				for (auto&& [from, to] : it->second) {
					auto from_node = rev_map[from];
					auto to_node = rev_map[to];
					cur_graph[from_node].push_back(to_node);
				}
				const auto sorted2 = topological_sort(cur_graph);
				if (sorted2.empty()) {
					return {};
				}
				for (auto&& node : sorted2) {
					ans.push_back(members[node]);
				}
			}
		}

		return ans;
    }
};
static void test(int n, int m, vector<int>&& group, vector<vector<int>>&& beforeItems) {
	output(Solution().sortItems(n, m, group, beforeItems));
}
static void run() {
	test(8, 2, get_list_int("[-1,-1,1,0,0,1,0,-1]"), get_matrix_int("[[],[6],[5],[6],[3,6],[],[],[]]"));
	test(8, 2, get_list_int("[-1,-1,1,0,0,1,0,-1]"), get_matrix_int("[[],[6],[5],[6],[3],[],[4],[]]"));
}
}

int main() {
	problem1::run();
	return 0;
}
