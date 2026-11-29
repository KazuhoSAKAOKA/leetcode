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

    vector<bool> friendRequests(int n, vector<vector<int>>& restrictions, vector<vector<int>>& requests) {
        const auto m = size(requests);
        vector<bool> ans;
        ans.reserve(m);
        union_find uf(n);

        auto get_pp = [&](int u, int v)-> pair<int, int> {
            const auto p1 = uf.root(u);
            const auto p2 = uf.root(v);
            return { min(p1,p2), max(p1,p2) };
            };

        auto check = [&](int u, int v)->bool {
            const auto [p1, p2] = get_pp(u, v);

            return all_of(cbegin(restrictions), cend(restrictions),
                [&](const vector<int>& a) {
                    const auto [q1, q2] = get_pp(a[0], a[1]);
                    return p1 != q1 || p2 != q2;
                });
            };


        for (auto&& req : requests) {
            auto u = req[0];
            auto v = req[1];
            if (uf.same(u, v)) {
                ans.push_back(true);
            }
            else {
                if (check(u, v)) {
                    uf.unite(u, v);
                    ans.push_back(true);
                }
                else {
                    ans.push_back(false);
                }
            }
        }

        return ans;
    }
};
static void test(int n, vector<vector<int>>&& restrictions, vector<vector<int>>&& requests) {
	output(Solution().friendRequests(n, restrictions, requests));
}
static void run() {
	test(3, get_matrix_int("[[0,1]]"), get_matrix_int("[[0,2],[2,1]]"));
	test(3, get_matrix_int("[[0,1]]"), get_matrix_int("[[1,2],[0,2]]"));
	test(5, get_matrix_int("[[0,1],[1,2],[2,3]]"), get_matrix_int("[[0,4],[1,2],[3,1],[3,4]]"));
}
}

int main() {
	problem1::run();
	return 0;
}
