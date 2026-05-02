#pragma once
#include <functional>
#include <string>
#include <vector>
#include <iostream>
#include <sstream>

struct TestCase {
    std::string name;
    std::function<void()> body;
};

inline std::vector<TestCase>& test_registry() {
    static std::vector<TestCase> r;
    return r;
}

#define REGISTER_TEST(name)                                                   \
    static void name();                                                       \
    static const int _reg_##name =                                            \
        (test_registry().push_back({#name, name}), 0);                        \
    static void name()

struct TestFailure : std::exception {
    std::string msg;
    explicit TestFailure(std::string m) : msg(std::move(m)) {}
    const char *what() const noexcept override { return msg.c_str(); }
};

#define EXPECT(cond)                                                          \
    do {                                                                      \
        if (!(cond)) {                                                        \
            std::ostringstream oss;                                           \
            oss << __FILE__ << ":" << __LINE__                                \
                << ": expectation failed: " #cond;                            \
            throw TestFailure(oss.str());                                     \
        }                                                                     \
    } while (0)

#define EXPECT_EQ(a, b)                                                       \
    do {                                                                      \
        auto _va = (a);                                                       \
        auto _vb = (b);                                                       \
        if (!(_va == _vb)) {                                                  \
            std::ostringstream oss;                                           \
            oss << __FILE__ << ":" << __LINE__                                \
                << ": " #a " != " #b                                          \
                << " (lhs=" << _va << ", rhs=" << _vb << ")";                 \
            throw TestFailure(oss.str());                                     \
        }                                                                     \
    } while (0)

inline int run_all_tests() {
    int failed = 0;
    for (auto &tc : test_registry()) {
        try {
            tc.body();
            std::cout << "[ OK ] " << tc.name << "\n";
        } catch (const TestFailure &e) {
            std::cout << "[FAIL] " << tc.name << ": " << e.what() << "\n";
            ++failed;
        } catch (const std::exception &e) {
            std::cout << "[FAIL] " << tc.name
                      << ": uncaught std::exception: " << e.what() << "\n";
            ++failed;
        } catch (...) {
            std::cout << "[FAIL] " << tc.name << ": uncaught unknown exception\n";
            ++failed;
        }
    }
    return failed;
}
