---
topic: Move Semantics & Value Categories
standard: C++11
tags: [cpp, memory, move-semantics, interview]
---

# Topic Title (e.g., Move Semantics & Value Categories)

Short summary paragraph explaining what the feature does, which C++ standard introduced it, and why it matters. Use **bold** for key terms, *italics* for emphasis, ~~strikethrough~~ for deprecated patterns (like ~~`std::auto_ptr`~~), and inline code like `std::move` or `T&&`.

> [!NOTE]
> Use `NOTE` for neutral context you want to spot quickly while revising.

> [!TIP]
> Use `TIP` for performance habits or cleaner idioms.

> [!IMPORTANT]
> Use `IMPORTANT` for rules that commonly come up in interviews.

> [!WARNING]
> Use `WARNING` for subtle bugs, undefined behavior, or dangling references.

> [!CAUTION]
> Use `CAUTION` for dangerous patterns like double-free or invalid pointer casts.

## Table of Contents

- [Key Concepts](#key-concepts)
- [Comparison Table](#comparison-table)
- [Diagrams](#diagrams)
- [Code Examples & Diffs](#code-examples--diffs)
- [Math & Complexity](#math--complexity)
- [Quick Revision Q&A](#quick-revision-qa)
- [Study Checklist & References](#study-checklist--references)

## Key Concepts

- First core rule kept concise for fast scanning.[^1]
- Second core rule with a relative link to source code: [Reference_l_r_values.cpp](./Reference_l_r_values.cpp).
- Jump straight to a section in another note: [Memory_segments_C.md](./Memory_segments_C.md).
  - Nested point for edge cases (e.g., moved-from objects stay valid but in an unspecified state).
  - Press <kbd>Ctrl</kbd> + <kbd>Shift</kbd> + <kbd>B</kbd> in VS Code to trigger your build task.

1. Ordered step one: identify whether an expression has identity.
2. Ordered step two: check whether its resources can be safely stolen.
3. Ordered step three: verify `noexcept` before storing in `std::vector`.

> "C++ makes it easy to shoot yourself in the foot; when you do, it blows your whole leg off." — Bjarne Stroustrup

## Comparison Table

| Category | Has Identity | Can Be Moved From | Typical Example |
| :--- | :---: | :---: | :--- |
| `lvalue` | Yes | No | Named variable `x` |
| `xvalue` | Yes | Yes | `std::move(x)` |
| `prvalue` | No | Yes | Literal `42` or temporary |

## Diagrams

### Option 1: Centered Image with Caption

<p align="center">
  <img src="./assets/MemoryManagement.png" alt="Stack vs. heap memory layout" width="500">
  <br>
  <em>Figure 1: Stack vs. heap layout</em>
</p>

### Option 2: Right-Aligned Image with Wrapped Text

<img align="right" src="./assets/MemoryManagement.png" alt="Stack vs. heap memory layout" width="350">

Short explanation paragraph that wraps neatly to the left of the diagram. Keep `clear="all"` directly below so later headings never float beside the image.

<br clear="all"/>

### Option 3: Inline Mermaid Diagram (No Image File Needed)

```mermaid
flowchart LR
    A[Expression] --> B{Has identity?}
    B -->|No| C[prvalue]
    B -->|Yes| D{Movable?}
    D -->|Yes| E[xvalue]
    D -->|No| F[lvalue]
```

## Code Examples & Diffs

### C++ Implementation

```cpp
#include <utility>

class Buffer {
public:
    Buffer(Buffer&& other) noexcept : data_(other.data_) {
        other.data_ = nullptr;
    }

private:
    int* data_ = nullptr;
};
```

### Before / After Diff

```diff
- Buffer(Buffer&& other) : data_(other.data_) {
+ Buffer(Buffer&& other) noexcept : data_(other.data_) {
      other.data_ = nullptr;
  }
```

### Build & Run Command

```bash
g++ -std=c++20 -Wall -Wextra -O2 Reference_l_r_values.cpp -o app && ./app
```

## Math & Complexity

Inline complexity notation works directly: moving a pointer-owning handle takes O(1) time, whereas deep-copying n elements takes O(n).

\[T_{\text{realloc}}(n) = \sum_{k=0}^{\lfloor \log_2 n \rfloor} 2^k = O(n)\]

## Quick Revision Q&A

<details>
<summary>Does <code>std::move</code> move anything at runtime?</summary>

No. It only casts its argument to an rvalue reference (`T&&`), allowing a move constructor or move assignment operator to run.

</details>

<details>
<summary>Why mark move constructors <code>noexcept</code>?</summary>

`std::vector` only moves elements during reallocation when the move constructor is `noexcept`; otherwise it copies them to preserve the strong exception guarantee.

</details>

## Study Checklist & References

- [x] Read core rules and value category table
- [x] Add diagram in `./assets/MemoryManagement.png`
- [ ] Compile and test with `-fsanitize=address,undefined`

---

[^1]: GitHub renders footnotes automatically at the bottom of the file and adds a jump-back arrow.
