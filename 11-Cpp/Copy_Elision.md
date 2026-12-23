---
topic: Copy Elision
standard: C++11, C++14, C++17
tags: [cpp, copying, move-semantics, interview]
---

# Copy Elision

 In english, elision is dropping of syllable or letter
Like "2 of the clock" being normally called as "2'o clock" in english. 
It is basically a compiler optimization, with no special keyword which does optimisation to avoid un-necessary copy or moving (for temporaries).

## Table of Contents

- [Key Concepts](#key-concepts)


## Key Concepts

Generally we have two kinds of copy i.e. sopy assignment & copy initialisation.

```
Widget a;              // default constructor
Widget a = widget{42}; // copy assignment
		
Widget c;
Widget d = c; // default constructor, then copy assignment
		
Widget e;
Widget f(e) ; // copy initialization

```

## The need. Why elision?

To drop un necessary copying
``` cpp
	String s = "Hello World";
	Step1 : create temp string with value "Hello World"
    Step2 : call copy constructor to copy temp object to s;
```

Here elision happens. It is an optional optimization, which can be turned off using compiler based flags, but only until C++14. Since  C++17 It is mandatory.

Otherwise extra `Copy Constructor` is called. Which is a expensive operation in itself. In scenarions when an arg is passed or value of class type is returned

## And how does it avoids extra copy ?
> Creates the value in place where it is to be returned, in caller's stack.

It is done in two ways actually.
1. NRVO (Named Return Value Optimisation)
```cpp
    MyObject foo()
    {
        MyObject o = MyObject(10); // NRVO
        return o;
    }
```
2. RVO (Return Value Optimisation)
```cpp
    MyObject foo()
    {
        return MyObject(10);  // RVO
    }
```

## Is this a new concept? How it transformed through the C++ versions?

No, it is not a new concept that existed since C++98. But through version it changed as non mandatory to mandatory feature.

Here is the timeline.

- RVO existed since C++ 98.
- From C++11, it also added move elision
- From C++17, RVO became mandatory.
- NRVO is optional, but recommended.

<code>-fno-elide-constructors</code> compiler flag to turn it off. Works only before C++17 for RVO. All major compiler support this. 

## When does NRVO/RVO not work?

0. Disabled via compiler flag <code>-fno-elide-constructors</code>
1. When object construction is out of current scope.
 ```cpp
    MyObj a = MyObj(3);
    MyObj foo() {
        return a;
    }
 ```
Because here compiler doesnt know when 'a' was created and where it would be returned.
 
2. When return type is not same as what's being returned.
 ```cpp
    class MyObjChild : public MyObj {
        public:
            MyObjChild() {
                ..
            }
    };

    MyObj inheritenceFailsRVO() {
        return MyObjChild();
    }
 ```

 3. Multiple return statements (for NRVO only)
  ```cpp
    MyObj example() {
        Myobj x1 = myObj(3);
        Myobj x2 = myObj(3);

        int a = rand()%100;
        if (a>5)
            return x1;
        return x2;
    }
 ```
 4. For complex return.

## Important Points

> `IMPORTANT` For not guaranteed RVO (e.g. NRVO) Copy or move is sufficient & needed.

> For guaranteed RVO (e.g. NRVO) NO Copy or move is required

> Non‑mandatory elision:
- Compiler might need to copy/move.
- Copy/move constructors must exist.
- If deleted → compile error.

> Mandatory elision (C++17):
- Compiler is required to construct directly in the destination.
- Copy/move constructors are not needed.
- They may be deleted without error.

> Downside of this optimisation is, with elision copy/move would still be possible (actually elided) which we may have explicitely deleted in our class. 

## Table of comparison
| Feature | RVO | NRVO |
| :--- | :---: | :---: |
| `Object Type` | Works with temporary objects | Works with named local objects | 
| `Return Example` | return ClassName(); | return obj; |
| `Optimization Goal` | Eliminates temporary return object | Eliminates copy of local variable |
| `How It Works` | Directly constructs object in caller’s memory | Reuses named object in return location |
| `Guarantee` | Often guaranteed in modern C++ (C++17+) | Not always guaranteed |
| `Performance Impact` | Improves performance by removing copies | Improves performance by removing copies |

## Questions
<details>
<summary>
Q1. Which branch allows guaranteed elision? Which allows only NRVO?

```
X make(bool flag) {
    if (flag)
        return X{};
    else {
        X a;
        return a;
    }
}
```

</summary>
Ans: 
return X{} → guaranteed elision

return a → NRVO only, not guaranteed
</details>

<details>
<summary>
Q2. Does this elide?

```
X make() {
    X a;
    X b;
    return a ? b : a;
}
```
</summary>
Ans) No.
NRVO requires returning one specific named variable, not a conditional expression.
</details>

<details>
<summary>
Q3. Does this compile? What happens?

```
struct X {
    X() {}
    X(const X&) = delete;
    X(X&&) { std::cout << "move\n"; }
};

X make() {
    return X{};
}

int main() {
    X x = make();
}
```
</summary>
Ans) Yes, it compiles.
Guaranteed elision means no copy/move is needed, so the deleted copy constructor is irrelevant.
</details>

## References

1. [Copy Elision in C++](https://www.geeksforgeeks.org/cpp/copy-elision-in-cpp/)

2. [C++ RVO: Return Value Optimization for Performance in Bloomberg C++ Codebases - Michelle Fae D'Souza](https://www.youtube.com/watch?v=WyxUilrR6fU)
