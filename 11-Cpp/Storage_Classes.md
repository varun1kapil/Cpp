1. Auto - all local variables by default, no default value. Scope is within the braces
2. Extern - a variable defined outside this file. Scope is 
3. Register - variables requested to be assigned a register ( for fast access, generally variables access in high frequency)
4. Static - file scope, defaults to 0. retains the value once updated
	1. Inside a function (static int count = 0;): Used when a function needs to remember its state across multiple calls without exposing that variable to the rest of the file (encapsulation). Even though it lives in .data/.bss for the whole program, the compiler restricts its name so no other function can touch it directly.
	2. Outside a function (static int file_state = 0;): Used to share state across multiple functions within the same .c file while preventing name collisions with globals of the same name in other .c files during linking.



Tabled Summary 

 **Factor** | **`auto`** | **`register`** | **`static` (Local & Global)** | **`extern`** |
|---|---|---|---|---|
| **Default Value** | **Garbage** (indeterminate). | **Garbage** (indeterminate). | **`0`** (zero-initialized). | **`0`** (if defined without an initializer). |
| **Access (Scope)** | **Block scope** (only inside the function/block where declared). | **Block scope** (only inside the function/block where declared). | **Local:** Block scope. **Global:** File scope (same `.c` file). | **File/Program scope** (accessible across multiple `.c` files). |
| **Linkage** | **No linkage.** | **No linkage.** | **Local:** No linkage. **Global:** Internal linkage. | **External linkage.** |
| **Value Retention (Lifetime)** | **Lost on block exit** (created on entry, destroyed on exit). | **Lost on block exit** (created on entry, destroyed on exit). | **Retained across calls** (lives until the program terminates). | **Retained across files** (lives until the program terminates). |
| **Storage Location** | **Call Stack.** | **CPU Register** (or Call Stack if registers are full). | **`.data`** (non-zero init) or **`.bss`** (zero/uninitialized). | **`.data`** (non-zero init) or **`.bss`** (zero/uninitialized). |
| **Address Operator (`&`)** | **Allowed** (`&x` works). | **Forbidden in C** (compile-time error; allowed in C++). | **Allowed** (`&x` works). | **Allowed** (`&x` works). |
| **Where Allowed** | Inside functions/blocks only. | Inside functions/blocks only. | Both inside functions and at file scope. | File scope (and block scope to reference an external global). |

Key Interview Caveats to Keep in Mind
- Declaration vs. Definition (extern): Writing extern int x; (without = value) does not allocate memory; it tells the linker that x is defined in another translation unit. Writing extern int x = 5; turns it into a definition and allocates storage in .data.
- register is only a compiler hint: Modern compilers ignore the register keyword for optimization purposes, but the language still strictly enforces the ban on &x in C.
- C++ Differences: In C++11 and later, auto was repurposed for type deduction (auto x = 5;), and register was deprecated/removed as a storage class specifier (though reserved).

		
	
