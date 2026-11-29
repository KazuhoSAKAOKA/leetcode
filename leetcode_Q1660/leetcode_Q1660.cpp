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
#include "./../utility/TreeNodeUtil.h"
using namespace std;

namespace problem1 {

class Solution {
public:
	TreeNode* correctBinaryTree(TreeNode* root) {
		vector<pair<TreeNode*, pair<TreeNode*, int>>> parents{ { root,{ nullptr, -1 } } };
		set<TreeNode*> parent_set;

		while (!parents.empty()) {
			vector<pair<TreeNode*, pair<TreeNode*, int>>> childs;
			set<TreeNode*> work_set;

			for (auto&& [ptr, acc] : parents) {
				if (ptr->left != nullptr) {
					if (parent_set.count(ptr->left) != 0) {
						auto [bad_parent, dir] = acc;
						if (dir == 0) {
							bad_parent->left = nullptr;
						}
						else {
							bad_parent->right = nullptr;
						}
						return root;
					}
					childs.push_back({ ptr->left,{ ptr, 0 } });
					work_set.insert(ptr->left);
				}
				if (ptr->right != nullptr) {
					if (parent_set.count(ptr->right) != 0) {
						auto [bad_parent, dir] = acc;
						if (dir == 0) {
							bad_parent->left = nullptr;
						}
						else {
							bad_parent->right = nullptr;
						}
						return root;
					}
					childs.push_back({ ptr->right,{ ptr, 1 } });
					work_set.insert(ptr->right);
				}
			}
			swap(parents, childs);
			swap(parent_set, work_set);
		}
		return root;
	}
};
static void test(TreeNode* root) {
	output_treenode(Solution().correctBinaryTree(root));
}

static void test1() {
	vector<TreeNode> instances{
		TreeNode(1), TreeNode(2), TreeNode(3),
	};
	instances[0].left = &instances[1];
	instances[0].right = &instances[2];
	instances[1].right = &instances[2];
	test(&instances[0]);
}

static void run() {
	test1();
}
}

namespace problem2 {
	static void test() {}
	static void run() {}
}

namespace problem3 {
	static void test() {}
	static void run() {}
}

namespace problem4 {
	static void test() {}
	static void run() {}
}

int main() {
	problem1::run();
	problem2::run();
	problem3::run();
	problem4::run();
	return 0;
}
