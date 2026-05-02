# leetcode-driver

A C++23 local test harness for LeetCode problems. Handles all I/O boilerplate so we can test solutions locally with the same input format LeetCode uses.

## Features

- Automatic parsing/printing for all common LeetCode types: `int`, `string`, `bool`, `vector<T>`, `TreeNode*`, `ListNode*`, tuples
- `dbg(...)` macro for debug-printing variables with names (up to 10 args)
- Multiple test cases in one run (separated by `---` in output)
- Input from stdin or file (`input.txt` by default)
- ASan + UBSan enabled for catching bugs early
- `#ifdef LC_LOCAL` guards let you paste the `Solution` class directly into LeetCode's editor

## Build

```bash
cmake -S . -B build && cmake --build build
```

Binary goes to `./bin/leetcode`. Run `ctest --test-dir build` to execute the harness self-tests.

## Usage

1. Write your solution in `leetcode.cpp`:

```cpp
class Solution
{
public:
    vector<int> twoSum(vector<int>& nums, int target) { /* ... */ }
};

#ifdef LC_LOCAL
int main(int argc, char **argv)
{
    run(&Solution::twoSum, argc, argv);
}
#endif
```

2. Run with input:

```bash
# from stdin
echo '[2,7,11,15] 9' | ./bin/leetcode

# from file
echo '[2,7,11,15] 9' > input.txt
./bin/leetcode input.txt

# multiple test cases in one file
cat > input.txt << 'EOF'
[2,7,11,15] 9
[3,2,4] 6
EOF
./bin/leetcode input.txt
```

3. Debug with `dbg()`:

```cpp
dbg(nums, target);  // prints: [nums = [2,7,11,15]] [target = 9]
```

The `dbg()` macro is stripped when compiling without `LC_LOCAL`, so it won't affect LeetCode submissions.

## Input format

Matches LeetCode's format: `[1,2,3]` for arrays, `"hello"` for strings, `[1,null,3]` for trees (level-order), `true`/`false` for bools. Multiple arguments are whitespace-separated.
