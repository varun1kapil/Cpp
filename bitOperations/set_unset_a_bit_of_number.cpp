#include <iostream>
using namespace std;

unsigned int getNumberAfterUnset(unsigned int n, int k) // num, 1
{
	unsigned int res { n & ~(1 << k)};
	//std::cout << " Unset number gen = " << res << endl;
	return res;
}

int getNumberAfterSet(int n, int k)
{
	int res = 1 << k;
	return (n| res);
}
int main() {
	// your code goes here
	int x{ 10 }; // 0000 1010
	int k = 4; // set to 0001 1010
	
	int num = 1; // 0000 0001
	int res { getNumberAfterSet(num, k)};
	std::cout << "Result = " << res << endl;
	
	int y {26}; // 0001 1010
	int c  = getNumberAfterUnset(y, k);
	cout << "Result = " << c << endl;
	return 0;
}