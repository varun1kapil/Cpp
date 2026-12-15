# Topic Title (e.g., Move Semantics & Value Categories)

Short summary paragraph explaining what the feature does, which C++ standard introduced it, and why it matters.

> [!NOTE]
> Use `NOTE`, `TIP`, `IMPORTANT`, `WARNING`, or `CAUTION` for quick rules you want to spot while revising.

## Key Concepts

- First core rule with inline code like `std::move` or `T&&`.
- Second core rule kept short for fast scanning.
- Link related source files directly: [Reference_l_r_values.cpp](./Reference_l_r_values.cpp).

## Comparison Table

| Category | Has Identity | Can Be Moved From | Typical Example |
| :--- | :---: | :---: | :--- |
| `lvalue` | Yes | No | Named variable `x` |
| `xvalue` | Yes | Yes | `std::move(x)` |
| `prvalue` | No | Yes | Literal `42` or temporary |

## Diagram

![Topic diagram](./assets/MemoryManagement.png)

## Code Example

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

## Quick Revision Q&A

<details>
<summary>Does <code>std::move</code> move anything at runtime?</summary>

No. It only casts its argument to an rvalue reference (`T&&`), allowing a move constructor or move assignment operator to run.
</details>
