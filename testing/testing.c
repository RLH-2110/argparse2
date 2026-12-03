#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <errno.h>
#include "../argpars2.h"

#ifndef NULL
#define NULL 0
#endif

/* global_argpars2_error is extern in argpars2.h and is set on any kind of error
   usually a string with the error is printed by argpars2.c
   global_argpars2_error is just a way to find out an error occured in program
*/





/* forward declarations for functions not in header */
bool Handle_found_arg(unsigned int argc, char *argv[],
                      struct S_ArgsInfo *args_info, size_t argv_index);
void Handle_copy_string(char *str_destination, char const * const str_source,
                        size_t *desination_index, size_t const destination_limit);

#define INIT_TEST(name) \
    char const * const testname = name; \
    fputs("RUNNING: ",  test_log); \
    fputs(testname,     test_log); \
    fputs("\n",         test_log); \
    fflush(test_log); \


#define END_TEST global_argpars2_error = 0;

#define TEST(condition) \
    if (condition) \
    { \
        num_tests_passed++; \
    } \
    else \
    { \
        num_tests_failed++; \
        fprintf( \
            test_log, \
            "FAIL: %s\n\tLine: %u\n\tFile: %s\n", \
            testname, \
            __LINE__, \
            __FILE__ \
        ); \
        fflush(test_log); \
    } 
/* macro end */

int main(){

    unsigned int num_tests_failed;
    unsigned int num_tests_passed;
    FILE *test_log;

    num_tests_failed = 0;
    num_tests_passed = 0;

    test_log = fopen("test.log","w");
    if (test_log == NULL){
        puts("Error! Coult not open test.log!");
        return EXIT_FAILURE; /*tests are useless without the output log*/
    }

#include "unit/helpers/ArCrILim.c"
#include "unit/helpers/limPriNL.c"
#include "unit/helpers/Validate.c"

#include "unit/interna/HanCpySt.c"



    fclose(test_log); test_log = NULL;

    if (num_tests_failed == 0){
        printf("passed all %u tests!\n",num_tests_passed);
        return EXIT_SUCCESS;
    }else{
        printf("passed %u out of %u tests!\nfailed %u tests\n"
               "see more details in test.log\n",
               num_tests_passed,
               num_tests_passed + num_tests_failed,
               num_tests_failed
               );
        return EXIT_FAILURE;
    }
    
}
