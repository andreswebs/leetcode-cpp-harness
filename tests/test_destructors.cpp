#include "leetcode.hpp"
#include "test_runner.hpp"

REGISTER_TEST(listnode_long_chain_destructor) {
    constexpr int N = 200000;
    auto *head = new ListNode{0};
    auto *cur = head;
    for (int i = 1; i < N; ++i) {
        cur->next = new ListNode{i};
        cur = cur->next;
    }
    delete head;  // must not stack-overflow
}

REGISTER_TEST(treenode_degenerate_right_chain_destructor) {
    constexpr int N = 200000;
    auto *root = new TreeNode{0};
    auto *cur = root;
    for (int i = 1; i < N; ++i) {
        cur->right = new TreeNode{i};
        cur = cur->right;
    }
    delete root;  // must not stack-overflow
}

REGISTER_TEST(treenode_degenerate_left_chain_destructor) {
    constexpr int N = 200000;
    auto *root = new TreeNode{0};
    auto *cur = root;
    for (int i = 1; i < N; ++i) {
        cur->left = new TreeNode{i};
        cur = cur->left;
    }
    delete root;  // must not stack-overflow
}
