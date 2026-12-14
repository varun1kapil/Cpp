------------------
command line args, env vars
------------------

   ![image_alt](https://github.com/varun1kapil/Cpp/blob/ccf5d30955206310aca5ee8fece06055c0e5e139/assets/MemoryManagement.png)
   ![imahe_alt](../assets/MemoryManagement.png)
	1. Stack - has max size limit
	2. Heap size can grow unlimited

Text [Code Segment]
	- Also called code segment. Contains machine code.
	- Read-only. So that nothing changes the code while it is executing
	- Also contains string literals (reason why they are immutable)
	
Initialised [Data segment]
	- Holds initialised global and static variables.
	- Aka "data" segment
	- Read//write accesible
	- Basically contains all initialised variables which will remain throughout the program
	- Adds size to exe of the program
	
Un-Initialised [.bss segment]
	- Block separated segment
	- Holds Un-initialised global and static variables.
	- All this data initalised to 0 after loading
	- Why ? 
	- Becoz, store size of the un-init array and initialised together at loading stage, that how saves 
	- Exe size
	
Heap Segment
	- Variable in size
	- Dynamic data handled
	- No upper limit on size, unlike stack

Stack Segment
	- Holds local variables
	- Each function has its own stack associated
	- Input args
	- Limited max size
	
	
** There is no bss after program has been loaded into memory
** BSS variables gets initialised and then both init and un=init segment combines 

//  ---------------------------------  Section 2 : Plain rough notes --------------------------//

//global
int a;                                         //bss->data (before loading -> after loading)
int b=10;                                 //init.data -> data
static int d=20;                    //init.data -> data
static int e; //bss->data

const int c=10; // ro, faster
void foo()
{
	const int f = 12; // stack only, bcoz of the scope
	static const h = 15; // ro.data
	static const k; // ro.data
	const int g = getValue(); // stack 
	static int j = getValue(); // data, using gaurd value changes after init
}

/------------------------------- after compilation, before loading ----/
------------------
command line args, env vars
------------------
stack (limited size)


heap
------------------
uninit(bss) 
------------------
init  
------------------
text (ro data+code)
------------------

/------------------------------- after loading ----------------------/
bss values are allocated and initialised
page-> 100 byte data segment se map kardiya
		MMU ne sab assign to 0 kardiya
	    thus doenst participate in the porject's binary

------------------
command line args, env vars - during runtime only
------------------
stack (limit)


heap     --> swap partition in case memory grows
------------------
Data - bss also initialised
------------------
text (ro)
------------------


bss - block started by symbol, not on disk
text - on disk
padding
	double 8
	char 1+7
	

Interview Pro-Tip: Always declare struct/class members ordered from largest alignment to smallest (double → int → short → char) to minimize wasted padding!


pointer to string literal needs to be const. 
	since they are pointing to literal outside
	
	char a[]= "hello" //"hello" literal is in the text section, then also copied to stack and pointed by 'a'
	char* b = "world" // "world" is literal goes to text section (ro), and b point  to that, so it cant be updated
			            // though pointer or anything

	
	
	//std::forward



