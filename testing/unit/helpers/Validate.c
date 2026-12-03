 /* reminder: this is inserted into the main function via #include */
{

#define FAKE_ARGV_MAX_LENGTH 5
char const * base = "Random_String";
char const * num_arg_15         = "15";
char const * num_arg_m17        = "-17";
char const * num_arg_too_big    = "99999999999999999999999999999999999999999999";

char const * fake_argv[FAKE_ARGV_MAX_LENGTH];

unsigned long const ul_20 = 20;
         long const  l_20 = 20;
unsigned long const ul_10 = 10;
         long const  l_10 = 10;

struct S_ArgLimit arg_limit;
Arg_create_ulong_limit(&arg_limit,&ul_20);


if (FAKE_ARGV_MAX_LENGTH < 2){
  puts("Meta Error in testing/unit/helpersValidate.c "
       "FAKE_ARGV_MAX_LENGTH should be above 2!");
  return 0;
}

#define ARG_CREATE_VALIDATOR_NULLCHECK(funct)                   \
    {                                                           \
        bool ret;                                               \
        INIT_TEST(#funct " null test");                         \
        ret = funct (0,1,NULL,&arg_limit,NULL,NULL);            \
        TEST(global_argpars2_error != false && ret == false);   \
        END_TEST;                                               \
    }

#define ARG_CREATE_VALIDATOR_TYPECHECK(funct)                   \
    {                                                           \
        bool ret;                                               \
        INIT_TEST(#funct " type test");                         \
        ret = funct (0,1,fake_argv,&arg_limit,NULL,NULL);       \
        TEST(global_argpars2_error != false && ret == false);   \
        END_TEST;                                               \
    }

#define ARG_CREATE_VALIDATOR_TEST1(funct,argv1,ret_conditon,arglimit_line)\
    {                                                                   \
        bool ret;                                                       \
        INIT_TEST(#funct " " #argv1 " " #arglimit_line                  \
                                " ret " #ret_conditon " false test");   \
        fake_argv[1] = argv1;                                           \
        arglimit_line;                                                  \
        ret = funct (0,1,fake_argv,&arg_limit,NULL,NULL);               \
        TEST(global_argpars2_error == false && ret ret_conditon false); \
        END_TEST;                                                       \
    }

    fake_argv[0] = base;
    fake_argv[1] = num_arg_15;
    
    puts("todo: write tests for validators.");

#ifndef ARGCONF_SKIP_NULL_CHECKS

    ARG_CREATE_VALIDATOR_NULLCHECK(Validator_signed_number_smaller_than);
    ARG_CREATE_VALIDATOR_NULLCHECK(Validator_signed_number_bigger_than);
    ARG_CREATE_VALIDATOR_NULLCHECK(Validator_unsigned_number_smaller_than);
    ARG_CREATE_VALIDATOR_NULLCHECK(Validator_unsigned_number_bigger_than);

    ARG_CREATE_VALIDATOR_NULLCHECK(Validator_number_non_zero);
    ARG_CREATE_VALIDATOR_NULLCHECK(Validator_stringlen_bigger_than);
    ARG_CREATE_VALIDATOR_NULLCHECK(Validator_stringlen_shorter_than);

#endif

#ifndef ARGCONF_SKIP_TYPE_CHECKS
    /*should be invalid for default validators*/
    arg_limit.m_type = ARGLIMIT_TYPE_CUSTOM_1; 

    ARG_CREATE_VALIDATOR_TYPECHECK(Validator_signed_number_smaller_than);
    ARG_CREATE_VALIDATOR_TYPECHECK(Validator_signed_number_bigger_than);
    ARG_CREATE_VALIDATOR_TYPECHECK(Validator_unsigned_number_smaller_than);
    ARG_CREATE_VALIDATOR_TYPECHECK(Validator_unsigned_number_bigger_than);

    /*ARG_CREATE_VALIDATOR_TYPECHECK(Validator_number_non_zero); dont need */
    ARG_CREATE_VALIDATOR_TYPECHECK(Validator_stringlen_bigger_than);
    ARG_CREATE_VALIDATOR_TYPECHECK(Validator_stringlen_shorter_than);
#endif

    fputs("\n------------------PENIS\n\n",stderr); fflush(stderr);
    ARG_CREATE_VALIDATOR_TEST1(
        Validator_signed_number_smaller_than,
        num_arg_15,
        !=,
        Arg_create_long_limit(&arg_limit,&l_20)
    );
    ARG_CREATE_VALIDATOR_TEST1(
        Validator_signed_number_smaller_than,
        num_arg_15,
        ==,
        Arg_create_long_limit(&arg_limit,&l_10)
    );
    ARG_CREATE_VALIDATOR_TEST1(
        Validator_signed_number_smaller_than,
        num_arg_too_big,
        ==,
        Arg_create_long_limit(&arg_limit,&l_10)
    );


}

#undef FAKE_ARGV_MAX_LENGTH
