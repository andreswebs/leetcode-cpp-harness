#include <iostream>
#include <sstream>
#include <string>
#include <vector>

#include "leetcode.hpp"
#include "test_runner.hpp"

namespace {

struct EchoIntsSolution {
    std::vector<int> echo(std::vector<int> nums, int target) {
        nums.push_back(target);
        return nums;
    }
};

struct AddSolution {
    int add(int a, int b) { return a + b; }
};

// RAII redirect of cin/cout buffers for the lifetime of a test.
class StreamRedirect {
public:
    StreamRedirect(std::stringstream &in, std::stringstream &out)
        : old_cin_(std::cin.rdbuf(in.rdbuf())),
          old_cout_(std::cout.rdbuf(out.rdbuf())) {}
    ~StreamRedirect() {
        std::cin.rdbuf(old_cin_);
        std::cout.rdbuf(old_cout_);
    }
    StreamRedirect(const StreamRedirect &) = delete;
    StreamRedirect &operator=(const StreamRedirect &) = delete;

private:
    std::streambuf *old_cin_;
    std::streambuf *old_cout_;
};

}  // namespace

REGISTER_TEST(run_single_case) {
    std::stringstream in("[1,2,3] 4\n");
    std::stringstream out;
    {
        StreamRedirect redirect(in, out);
        run(&EchoIntsSolution::echo);
    }
    EXPECT_EQ(out.str(), std::string("[1,2,3,4]\n"));
}

REGISTER_TEST(run_multiple_cases_emit_separator) {
    std::stringstream in("1 2\n10 20\n100 200\n");
    std::stringstream out;
    {
        StreamRedirect redirect(in, out);
        run(&AddSolution::add);
    }
    // Separator must appear between cases (twice for three cases) and not
    // before the first case.
    EXPECT_EQ(out.str(), std::string("3\n---\n30\n---\n300\n"));
}

REGISTER_TEST(run_two_cases_separator_position) {
    std::stringstream in("[1] 2\n[3,4] 5\n");
    std::stringstream out;
    {
        StreamRedirect redirect(in, out);
        run(&EchoIntsSolution::echo);
    }
    const std::string s = out.str();
    EXPECT_EQ(s, std::string("[1,2]\n---\n[3,4,5]\n"));
    // Defensive: sanity-check that no separator precedes the first result.
    EXPECT(s.rfind("---", 0) == std::string::npos);
}
