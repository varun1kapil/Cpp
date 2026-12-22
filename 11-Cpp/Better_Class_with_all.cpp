#include <iostream>
#include <cstring>

using namespace std;
class myDynamicInt
{
	int* n;
public:
	myDynamicInt() {
	    cout << "** Default constructor called" << endl;
	    n = new int(0);
	}
	
	myDynamicInt(int a) {
	    cout << "** Argumented constructor called, with value = " << a << endl;
        n = new int(a);
	}
	
	myDynamicInt(const myDynamicInt& other) : 
	n (other.n ? new int(*other.n) : nullptr) {
	    cout << "** Copy constructor called" << endl;
	}
	
	myDynamicInt& operator=(const myDynamicInt& other) {
	    cout << " Assignment operator called" << endl;
	    // NO need to 'new' generally
	    if (&other != this) {
	        if (!other.n) {
	           delete n; 
	           n = nullptr;
	        } else if (!n) {
	            n = new int(*other.n);
	        } else {
	            *n = *other.n;
	        }
	    }
	    return *this;
	}
	
	myDynamicInt(myDynamicInt&& other) {
	    cout << "** Move constructor called" << endl;
	    n = other.n;
	    other.n = nullptr;
	}

    myDynamicInt& operator=(myDynamicInt&& other) {
        cout << "** Move Assignment called" << endl;
        if (this != &other) {
            delete n;
            n = other.n;
            other.n = nullptr;
        }
        return *this;
    }
	
	~myDynamicInt() {
	    cout << "~Destructor called" << endl;
	    if (n!= nullptr) {
	        cout << " Not a nullptr" <<endl;
	        delete n;
	    } else { 
	        cout << " A nullptr" <<endl;
	    }
	}
	
	void set(int val) {
	    *n = val;
	}
	void display() {
		cout << "  Value of integer = " << *n <<endl;
	}
	void getAddress() {
	    cout << " address = " << n << endl;
	}
};

int main()
{
    myDynamicInt i0; // Default constructor
    i0.display();
    
	myDynamicInt i1(100);
	i1.display();
	myDynamicInt i2{i1}; // Copy constructor
	//  myDynamicInt i100 = i1; // Copy constructor
	i1.set(50);
	i1.display();
	i2.display();
	
	myDynamicInt i3; // Default constructor
	i3 = i2; // call operator =
	i3.display();

    std::cout << " Pointer i2.Int (before)=> "; 
	i2.getAddress();
	// Move constructor
	myDynamicInt i4 { std::move(i2) }; // if no move-constructor, calls copy constructor & do Lvalue heavy copy
	std::cout << " Pointer i2.Int (after) => "; 
	i2.getAddress();
	std::cout << " Pointer i4.Int => "; 
	i4.getAddress();
	
	//Move Assignment
	myDynamicInt i5; // default constructor first
	std::cout << " Pointer i4.Int (before)=> "; 
	i4.getAddress();
	i5 = std::move(i4);
    std::cout << " Pointer i5.Int (after) => "; 
	i5.getAddress();
	std::cout << " Pointer i4.Int => "; 
	i4.getAddress();

	myDynamicInt i10{100};
	//myDynamicInt i11 { std::move_if_no_except(i10) }; // C++20
	/* This gauarantees move only when move op is exception safe, i.e. move const has keyword `noexcept` at end
	Otherwise, it falls back to copy constructor */
	
	return 0;
}
