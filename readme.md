# Argparse 2
This is still in development, I will finish the README later.  
The project is non-functional as of yet.  
    
This is just some sort of library, I will use to replace my old argparse library.  
Only 3 files will be required, **argpars2.c**, **argpars2.h** and **argpconf.h**  
  
The goal is a system where args are specified by the main program, configured 
via multiple structs and functions. it is also intented to not allocate any 
memory, only using the stack.  
  
Once everything is defined, all argument parsing, validating and writing to  
variables will be handled by just one function call.  
  
**argpconf.h**  will be used to configure the 'library' it may work as a static  
library, but it's not intended to be used as such, the plan is to just keep it  
as header files.  
  
Tests will be in a test directory. There is already a names.py file, which   
checks files for the 8.3 file name rule.

all dirs and files except the .git directory and the .gitignore file,  
every file will follow the 8.3 filename standard.  
An 80 characters per line limit is targeted, but will occasionally be broken.  

documentation for the functions will be in docs/funcdoc.md and docs/stucdoc.md  

optional 'libraries' are in optlibs/ and are mainly used for testing.


Assumption made in this library:
1. A byte is 8 bits
