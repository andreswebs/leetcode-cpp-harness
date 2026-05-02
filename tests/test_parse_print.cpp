#include <sstream>
#include <string>
#include <tuple>
#include <vector>

#include "leetcode.hpp"
#include "test_runner.hpp"

namespace {

template <typename T>
std::string round_trip(const std::string &input) {
    std::stringstream in(input);
    T parsed = parse<T>(in);
    std::stringstream out;
    print_impl(out, parsed, false);
    return out.str();
}

// Free a TreeNode/ListNode after we've inspected it. Used so that the
// destructors get exercised under ASan.
template <typename T>
void free_handle(T *p) {
    delete p;
}

}  // namespace

REGISTER_TEST(parse_print_int) {
    EXPECT_EQ(round_trip<int>("42"), std::string("42"));
    EXPECT_EQ(round_trip<int>("-1"), std::string("-1"));
    EXPECT_EQ(round_trip<int>("0"), std::string("0"));
}

REGISTER_TEST(parse_print_bool_scalar) {
    EXPECT_EQ(round_trip<bool>("true"), std::string("true"));
    EXPECT_EQ(round_trip<bool>("false"), std::string("false"));
}

REGISTER_TEST(parse_print_string) {
    EXPECT_EQ(round_trip<std::string>("\"hello\""), std::string("\"hello\""));
    EXPECT_EQ(round_trip<std::string>("\"\""), std::string("\"\""));
    EXPECT_EQ(round_trip<std::string>("\"with spaces\""),
              std::string("\"with spaces\""));
}

REGISTER_TEST(parse_print_char) {
    EXPECT_EQ(round_trip<char>("\"a\""), std::string("\"a\""));
}

REGISTER_TEST(parse_print_vector_int) {
    EXPECT_EQ(round_trip<std::vector<int>>("[]"), std::string("[]"));
    EXPECT_EQ(round_trip<std::vector<int>>("[1]"), std::string("[1]"));
    EXPECT_EQ(round_trip<std::vector<int>>("[1,2,3]"), std::string("[1,2,3]"));
    EXPECT_EQ(round_trip<std::vector<int>>("[-1,0,1]"), std::string("[-1,0,1]"));
}

REGISTER_TEST(parse_print_vector_bool) {
    EXPECT_EQ(round_trip<std::vector<bool>>("[true,false,true]"),
              std::string("[true,false,true]"));
    EXPECT_EQ(round_trip<std::vector<bool>>("[]"), std::string("[]"));
}

REGISTER_TEST(parse_print_vector_string) {
    EXPECT_EQ(round_trip<std::vector<std::string>>("[\"a\",\"b\",\"c\"]"),
              std::string("[\"a\",\"b\",\"c\"]"));
    EXPECT_EQ(round_trip<std::vector<std::string>>("[]"), std::string("[]"));
}

REGISTER_TEST(parse_print_vector_vector_int) {
    EXPECT_EQ(round_trip<std::vector<std::vector<int>>>("[[1,2],[3,4]]"),
              std::string("[[1,2],[3,4]]"));
    EXPECT_EQ(round_trip<std::vector<std::vector<int>>>("[[]]"),
              std::string("[[]]"));
    EXPECT_EQ(round_trip<std::vector<std::vector<int>>>("[]"),
              std::string("[]"));
}

REGISTER_TEST(parse_print_tuple) {
    using TT = std::tuple<int, std::string>;
    EXPECT_EQ(round_trip<TT>("{1,\"hi\"}"), std::string("{1,\"hi\"}"));
}

REGISTER_TEST(parse_print_listnode_empty) {
    std::stringstream in("[]");
    ListNode *head = parse<ListNode *>(in);
    EXPECT(head == nullptr);
    free_handle(head);
}

REGISTER_TEST(parse_print_listnode_single) {
    std::stringstream in("[1]");
    ListNode *head = parse<ListNode *>(in);
    EXPECT(head != nullptr);
    EXPECT_EQ(head->val, 1);
    EXPECT(head->next == nullptr);

    std::stringstream out;
    print_impl(out, head, false);
    EXPECT_EQ(out.str(), std::string("[1]"));
    free_handle(head);
}

REGISTER_TEST(parse_print_listnode_chain) {
    std::stringstream in("[1,2,3]");
    ListNode *head = parse<ListNode *>(in);
    EXPECT(head != nullptr);
    EXPECT_EQ(head->val, 1);
    EXPECT_EQ(head->next->val, 2);
    EXPECT_EQ(head->next->next->val, 3);
    EXPECT(head->next->next->next == nullptr);

    std::stringstream out;
    print_impl(out, head, false);
    EXPECT_EQ(out.str(), std::string("[1,2,3]"));
    free_handle(head);
}

// Tree round-trips: print emits trailing `null` slots for the last level,
// so the printed form is a normalized expansion of the input.
REGISTER_TEST(parse_print_treenode_empty) {
    std::stringstream in("[]");
    TreeNode *root = parse<TreeNode *>(in);
    EXPECT(root == nullptr);

    std::stringstream out;
    print_impl(out, root, false);
    EXPECT_EQ(out.str(), std::string("[]"));
    free_handle(root);
}

REGISTER_TEST(parse_print_treenode_single) {
    std::stringstream in("[1]");
    TreeNode *root = parse<TreeNode *>(in);
    EXPECT(root != nullptr);
    EXPECT_EQ(root->val, 1);
    EXPECT(root->left == nullptr);
    EXPECT(root->right == nullptr);

    std::stringstream out;
    print_impl(out, root, false);
    EXPECT_EQ(out.str(), std::string("[1,null,null]"));
    free_handle(root);
}

REGISTER_TEST(parse_print_treenode_balanced) {
    std::stringstream in("[1,2,3]");
    TreeNode *root = parse<TreeNode *>(in);
    EXPECT_EQ(root->val, 1);
    EXPECT_EQ(root->left->val, 2);
    EXPECT_EQ(root->right->val, 3);
    EXPECT(root->left->left == nullptr);
    EXPECT(root->left->right == nullptr);
    EXPECT(root->right->left == nullptr);
    EXPECT(root->right->right == nullptr);

    std::stringstream out;
    print_impl(out, root, false);
    EXPECT_EQ(out.str(),
              std::string("[1,2,3,null,null,null,null]"));
    free_handle(root);
}

REGISTER_TEST(parse_print_treenode_with_null_left) {
    std::stringstream in("[1,null,2,3]");
    TreeNode *root = parse<TreeNode *>(in);
    EXPECT_EQ(root->val, 1);
    EXPECT(root->left == nullptr);
    EXPECT_EQ(root->right->val, 2);
    EXPECT_EQ(root->right->left->val, 3);
    EXPECT(root->right->right == nullptr);

    std::stringstream out;
    print_impl(out, root, false);
    EXPECT_EQ(out.str(),
              std::string("[1,null,2,3,null,null,null]"));
    free_handle(root);
}

REGISTER_TEST(parse_print_treenode_with_null_right) {
    std::stringstream in("[1,2,null,3]");
    TreeNode *root = parse<TreeNode *>(in);
    EXPECT_EQ(root->val, 1);
    EXPECT_EQ(root->left->val, 2);
    EXPECT(root->right == nullptr);
    EXPECT_EQ(root->left->left->val, 3);
    EXPECT(root->left->right == nullptr);

    std::stringstream out;
    print_impl(out, root, false);
    EXPECT_EQ(out.str(),
              std::string("[1,2,null,3,null,null,null]"));
    free_handle(root);
}

REGISTER_TEST(parse_print_treenode_classic) {
    const std::string input =
        "[5,4,8,11,null,13,4,7,2,null,null,null,1]";
    std::stringstream in(input);
    TreeNode *root = parse<TreeNode *>(in);

    EXPECT_EQ(root->val, 5);
    EXPECT_EQ(root->left->val, 4);
    EXPECT_EQ(root->right->val, 8);
    EXPECT_EQ(root->left->left->val, 11);
    EXPECT(root->left->right == nullptr);
    EXPECT_EQ(root->right->left->val, 13);
    EXPECT_EQ(root->right->right->val, 4);
    EXPECT_EQ(root->left->left->left->val, 7);
    EXPECT_EQ(root->left->left->right->val, 2);
    EXPECT(root->right->left->left == nullptr);
    EXPECT(root->right->left->right == nullptr);
    EXPECT(root->right->right->left == nullptr);
    EXPECT_EQ(root->right->right->right->val, 1);

    std::stringstream out;
    print_impl(out, root, false);
    // Structure preserved; trailing-null slots for the final level are
    // emitted by print_impl per its documented behavior.
    EXPECT_EQ(
        out.str(),
        std::string("[5,4,8,11,null,13,4,7,2,null,null,null,1,"
                    "null,null,null,null,null,null]"));
    free_handle(root);
}
