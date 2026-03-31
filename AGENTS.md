# CLAUDE.md

## Build & Run

```bash
cmake -S . -B build && cmake --build build
echo '[1,2,3] 4' | ./bin/leetcode
```

## Workflow

- Write solutions in `leetcode.cpp` inside the `Solution` class
- Point `run(&Solution::methodName, argc, argv)` at the method to test
- The `#ifdef LC_LOCAL` guards must stay — they allow pasting the Solution class directly into LeetCode
- `leetcode.hpp` is the driver/harness — don't modify it when solving problems
