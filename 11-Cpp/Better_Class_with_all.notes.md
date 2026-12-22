<details>
<summary>what if exception thrown while moving
<code>s2 = std::move(s1); </code> </summary>

This means half of the info moved, leads to bad/invalid state so we should have something to restore states

</details>


> To the rescue is
std::move_if_noexcept()

> Only move if it is gauranteed that move ops cant throw exception. else fall back to copy semantics.

> Add 'noexcept' keyword to move assignment and constructor. In case of exceptions while moving through <code>'std::move_if_noexcept()'</code> will fallback to copy operations.



## Rule of 5:
Define all the 5 together
1. Destructor
2. Copy constructor
3. Copy assignment
4. Move constructor
5. Move assignment

Otherwise issues of
1. Resource leaks
2. double delete
3. invalid ownership

## Rule of 0:
if no managing resource
and if none of special member functions defined, compiler synthesis the all 5 itself.
If, any one of the special member function is defined then you should write all 5. Else issues which are detailed below.

## What if only 1 of them is implemented. What happens to rest 4?
    Are those generated with deafult impl or deleted ?
    
Now what if one of the 5 is user defined and rest absent. To understand follow table below.
> General rule: 
    
    1. Rule of 3 is followed, to support backward compatibility of C++ versions. i.e One of CC, constructor or destructor are user defined then other 2 are defaulted, but with shallow copying (which is not desired)
    
    2. If only one of move op is defined, other move op is 'not declared' i.e. still cant be used. Copy ops are deleted.
    3. If only copy Ops are defined, Move ops are not declared but those fall back to copy ops, so they can be attempted to be callebut falls back to copy ops. 

<p align="center">
  <img src="../assets/RuleOf5.png" alt="What If only 1 custom impl" width="1000">
  <br>
  <em>Figure : Scenarios</em>
</p>

<details>
<summary>Does <code>constructor_name() = default</code> makes it user defined or default ?</summary>

It is also counted as user defined and rules according to that are followed.

</details>





