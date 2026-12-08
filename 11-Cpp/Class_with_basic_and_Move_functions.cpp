// Complete class implementation

#include <iostream>
#include <cstring> // for strlen
using namespace std;

class myString
{
	char* s;

public:
    myString() = default;
    
	myString(const char* n)  // arg Constructor
	{
	    int len =strlen(n);
	    cout << "** Arg Constructor called." << endl; 
	    s = new char[len];
		strcpy(s, n);
		s[len] = '\0';
	}
	myString(const myString& source) // copy constructor
	{
	    cout << "** Copy constructor called." << endl;
	    int len = strlen(source.s);
	    s = new char[len + 1];
	    strcpy(s, source.s);
	    s[len] = '\0';
	}
	void operator=(const myString& source) // = assignment operator overload
	{
	    cout << "** assignment = operator called." << endl;
	    int len = strlen(source.s);
	    delete[] s;
	    s = new char[len + 1];
	    strcpy(s, source.s);
	    s[len] = '\0';
	}
	~myString() // Destructor
	{
	    //cout << "Destructor called " << endl;
	    delete[] s;
	}

	myString(myString&& source) // move constructor
	{
	    cout << "** Move constructor called " << endl;
	    s = source.s;
	    source.s = nullptr;
	}
	myString& operator=(myString&& source)  // move assignment
	{
	    cout << "** Move assignment called " << endl;
	    if (this != &source) 
	    {
	        //if (s!=nullptr)
	        delete[] s;
	        s = source.s;
	        source.s = nullptr;
	    }
	    return *this;
	}
	
	
	// ------------------------ //
	void get()
	{
	    if (this == nullptr) {
	        cout << " !! It is nullptr" << endl;
	        return;
	    }
	    cout << "value is = ";
	    for(int i=0;  s[i]!='\0'; i++)
	        cout <<s[i];
	    cout << endl;
	}
	
	void update(const char* n, int len)
	{
	    cout << "** Update called " << endl;
	    delete[] s;
	    s = new char[len+1];
	    strcpy(s, n);
	}
};

int main() 
{
	myString s1("varun"); // call arg constructor
	s1.get();
	
	myString s2(s1); // call copy constructor
	cout << " String s2 created. ";
	s2.get();
	
	s1.update("Aaradhya", 8);
	cout << "After update s1 to 'Aaradhya' ";
	s1.get();
	cout << "After update of s1, s2.  is ";
	s2.get();
	
	myString s3("varun");
	s3 = s2; // call assignment op
	s2.update("Aaradhya", 8);
	cout << "S3 is ";
	s3.get();
	
	cout << "Calling Move constructor on s3 to set s4" << endl;
	myString s4(std::move(s3));
	//cout << "S3 is ";
	//s3.get(); // nullptr error
	cout << "S4 is ";
	s4.get();
	
	cout << "Calling Move assignment on s4 to set s5" << endl;
	myString s5("check");
	s5 = std::move(s4);
	//cout << "S4 is " << endl;
	//s4.get();
	cout << "S5 is ";
	s5.get();
	
	return 0;
}

// --- OUTPUT ----------------//
/*
** Arg Constructor called.
value is = varun
** Copy constructor called.
 String s2 created. value is = varun
** Update called 
After update s1 to 'Aaradhya' value is = Aaradhya
After update of s1, s2.  is value is = varun
** Arg Constructor called.
** assignment = operator called.
** Update called 
S3 is value is = varun
Calling Move constructor on s3 to set s4
** Move constructor called 
S4 is value is = varun
Calling Move assignment on s4 to set s5
** Arg Constructor called.
** Move assignment called 
S5 is value is = varun
*/