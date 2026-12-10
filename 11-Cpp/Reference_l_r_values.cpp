#include <iostream>
using namespace std;

int sum(int& x, int& y) { // lvalue refrence
    std::cout <<" Lvalue ref called" << std::endl;
	return (x+y);
}

int sum(int&& x, int&& y) { // Rvalue refrence
    std::cout <<" Rvalue ref called" << std::endl;
	return (x+y);
}

int main()
{
	int a=10;
	int b=20;
	
	a=30; // lvalue modifiable
	
	int c = sum(a,b);
	int d = sum(50,60); 

	return 0;
}

/*
int main()
{
    using namespace std;
	int a=10;
	static int b=20;
	
	a=30; // lvalue modifiable
	
	int c = sum(a,b);
	int d = sum(50,60); // rvalues - refrences are bind

	int& aRef = a; // main stack
	// it is a lvalue reference, NOT a lvalue nor rvalue
	aRef = b; 
	cout << "a=" << a << endl;
	cout << "b=" << b << endl;
	cout << "aRef = " << aRef << endl;
	b=100;
	cout << "aRef = " << aRef << endl;
	cout << "a=" << a << endl;
	
	std::string s{"Tanisha"};
	s.append("Garg");
	

	return 0;
}*/