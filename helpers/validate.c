/* reminder: this is inserted into argpars2.c via #include */

/* error format reminder:
   %n = argName, %s = short arg name, %0 = the arg name the user used, 
   %L = limit (uses Limit_printer), %1 = the first parameter the user entered,
   %2 or more, will continue this pattern up to 9) %% = %
*/

/*
    REMINDER: THESE ONLY CHECK THE FIRST PARAMETER OF AN ARG!
    if you want different behavior just write your own.
*/

#define ARG_VALIDATORS_DEFAULT_CHECKS()                                     \
    if (argv == NULL){                                                      \
        fputs("Validator_number_smaller_than argv NULL error!\n",stderr);     \
        global_argpars2_error = 1;                                          \
        return false;                                                       \
    }

#define PRINT_ERRORSTRING(str) Print_errorstring(           \
                args_info,                                  \
                str,                                        \
                arg_limit,                                  \
                start,                                      \
                length,                                     \
                argv                                        \
            );  

/* ##m_Validator implementations ##*/

bool Validator_signed_number_smaller_than   (
            unsigned short const start, 
            unsigned char const length, 
            char const * const argv[],
            struct S_ArgLimit const * const arg_limit /* <-may be null*/,
            struct S_ArgsInfo const * const args_info, 
                                 /* ^ should be set, but may be null in tests*/
            char const * error_string
         )
{
    long number_a;
    long number_b;

    ARG_VALIDATORS_DEFAULT_CHECKS();

    if (arg_limit == NULL){
        fputs("Validator_signed_number_smaller_than needs an arg_limit!\n",stderr);     
        return false;
    }
#ifndef ARGCONF_SKIP_TYPE_CHECKS
    if (arg_limit->m_type != ARGLIMIT_TYPE_INT){
        fputs("Validator_signed_number_smaller_than type error!\n",stderr);     
        global_argpars2_error = 1;                                          
        return false;                
    }
#endif

    number_a = strtol(argv[start + 1],NULL,0);
    number_b = Arg_convert_data_to_l(arg_limit);

    if (number_a < number_b && errno != ERANGE)
        return true;
  
    if (error_string == NULL){
        PRINT_ERRORSTRING("%0: %1 must be smaller than %L!\n");
    }
    else{
        PRINT_ERRORSTRING(error_string);
    }
    return false;
}



bool Validator_signed_number_bigger_than    (
            unsigned short const start, 
            unsigned char const length, 
            char const * const argv[],
            struct S_ArgLimit const * const arg_limit /* <-may be null*/,
            struct S_ArgsInfo const * const args_info,
                                /* ^ should be set, but may be null in tests*/
            char const * error_string /* <-may be null*/
         )
{
    long number_a;
    long number_b;

    ARG_VALIDATORS_DEFAULT_CHECKS();

    if (arg_limit == NULL){
        fputs("Validator_signed_number_bigger_than needs an arg_limit!\n",stderr);     
        return false;
    }
#ifndef ARGCONF_SKIP_TYPE_CHECKS
    if (arg_limit->m_type != ARGLIMIT_TYPE_INT){
        fputs("Validator_signed_number_bigger_than type error!\n",stderr);     
        global_argpars2_error = 1;                                          
        return false;                
    }
#endif

    number_a = strtol(argv[start + 1],NULL,0);
    number_b = Arg_convert_data_to_l(arg_limit);

    if (number_a > number_b && errno != ERANGE)
        return true;
  
    if (error_string == NULL){
        PRINT_ERRORSTRING("%0: %1 must be bigger than %L!\n");
    }
    else{
        PRINT_ERRORSTRING(error_string);
    }
    return false;
}

bool Validator_unsigned_number_smaller_than   (
            unsigned short const start, 
            unsigned char const length, 
            char const * const argv[],
            struct S_ArgLimit const * const arg_limit /* <-may be null*/,
            struct S_ArgsInfo const * const args_info,
                                /* ^ should be set, but may be null in tests*/
            char const * error_string /* <-may be null*/
         ){
    unsigned long number_a;
    unsigned long number_b;

    ARG_VALIDATORS_DEFAULT_CHECKS();

    if (arg_limit == NULL){
        fputs("Validator_unsigned_number_smaller_than needs an arg_limit!\n",stderr);     
        return false;
    }
#ifndef ARGCONF_SKIP_TYPE_CHECKS
    if (arg_limit->m_type != ARGLIMIT_TYPE_UINT){
        fputs("Validator_unsigned_number_smaller_than type error!\n",stderr);     
        global_argpars2_error = 1;                                          
        return false;                
    }
#endif

    number_a = strtol(argv[start + 1],NULL,0);
    number_b = Arg_convert_data_to_ul(arg_limit);

    if (number_a < number_b && errno != ERANGE)
        return true;
  
    if (error_string == NULL){
        PRINT_ERRORSTRING("%0: %1 must be smaller than %L!\n");
    }
    else{
        PRINT_ERRORSTRING(error_string);
    }
    return false;
}

bool Validator_unsigned_number_bigger_than    (
            unsigned short const start, 
            unsigned char const length, 
            char const * const argv[],
            struct S_ArgLimit const * const arg_limit /* <-may be null*/,
            struct S_ArgsInfo const * const args_info,
                                /* ^ should be set, but may be null in tests*/
            char const * error_string /* <-may be null*/
         )
{
    unsigned long number_a;
    unsigned long number_b;

    ARG_VALIDATORS_DEFAULT_CHECKS();

    if (arg_limit == NULL){
        fputs("Validator_unsigned_number_bigger_than needs an arg_limit!\n",stderr);     
        return false;
    }
#ifndef ARGCONF_SKIP_TYPE_CHECKS
    if (arg_limit->m_type != ARGLIMIT_TYPE_INT){
        fputs("Validator_unsigned_number_bigger_than type error!\n",stderr);     
        global_argpars2_error = 1;                                          
        return false;                
    }
#endif

    number_a = strtol(argv[start + 1],NULL,0);
    number_b = Arg_convert_data_to_ul(arg_limit);

    if (number_a > number_b && errno != ERANGE)
        return true;
  
    if (error_string == NULL){
        PRINT_ERRORSTRING("%0: %1 must be bigger than %L!\n");
    }
    else{
        PRINT_ERRORSTRING(error_string);
    }
    return false;
}

bool Validator_number_non_zero       (
            unsigned short const start, 
            unsigned char const length, 
            char const * const argv[],
            struct S_ArgLimit const * const arg_limit /* <-may be null*/,
            struct S_ArgsInfo const * const args_info,
            char const * error_string /* <-may be null*/
         )
{
    unsigned long number_a;

    ARG_VALIDATORS_DEFAULT_CHECKS();

    number_a = strtol(argv[start + 1],NULL,0);

    if (number_a != 0 && errno != ERANGE)
        return true;
  
    if (error_string == NULL){
        PRINT_ERRORSTRING("%0: %1 cant be zero!\n");
    }
    else{
        PRINT_ERRORSTRING(error_string);
    }
    return false;
}

bool Validator_stringlen_bigger_than (
            unsigned short const start, 
            unsigned char const length, 
            char const * const argv[],
            struct S_ArgLimit const * const arg_limit /* <-may be null*/,
            struct S_ArgsInfo const * const args_info,
                                /* ^ should be set, but may be null in tests*/
            char const * error_string /* <-may be null*/
         )
{
    char const * str;
    unsigned long str_len_limit;

    ARG_VALIDATORS_DEFAULT_CHECKS();

    if (arg_limit == NULL){
        fputs("Validator_stringlen_bigger_than needs an arg_limit!\n",stderr);     
        return false;
    }
#ifndef ARGCONF_SKIP_TYPE_CHECKS
    if (arg_limit->m_type != ARGLIMIT_TYPE_STRING_LENGTH){
        fputs("Validator_stringlen_bigger_than type error!\n",stderr);     
        global_argpars2_error = 1;                                          
        return false;                
    }
#endif

    str = argv[start + 1];
    str_len_limit = Arg_convert_data_to_ul(arg_limit);

    if (strlen(str) > str_len_limit)
        return true;
  
    if (error_string == NULL){
        PRINT_ERRORSTRING("%0: %1 must be longer than %L!\n");
    }
    else{
        PRINT_ERRORSTRING(error_string);
    }
    return false;
}


bool Validator_stringlen_shorter_than(
            unsigned short const start, 
            unsigned char const length, 
            char const * const argv[],
            struct S_ArgLimit const * const arg_limit /* <-may be null*/,
            struct S_ArgsInfo const * const args_info,
                                /* ^ should be set, but may be null in tests*/
            char const * error_string /* <-may be null*/
         )
{
    char const * str;
    unsigned long str_len_limit;

    ARG_VALIDATORS_DEFAULT_CHECKS();

    if (arg_limit == NULL){
        fputs("Validator_stringlen_shorter_than needs an arg_limit!\n",stderr);     
        return false;
    }
#ifndef ARGCONF_SKIP_TYPE_CHECKS
    if (arg_limit->m_type != ARGLIMIT_TYPE_STRING_LENGTH){
        fputs("Validator_stringlen_shorter_than type error!\n",stderr);     
        global_argpars2_error = 1;                                          
        return false;                
    }
#endif

    str = argv[start + 1];
    str_len_limit = Arg_convert_data_to_ul(arg_limit);

    if (strlen(str) < str_len_limit)
        return true;
  
    if (error_string == NULL){
        PRINT_ERRORSTRING("%0: %1 must be shorter than %L!\n");
    }
    else{
        PRINT_ERRORSTRING(error_string);
    }
    return false;
}

/* todo: maybe only implement those if my custom cross platform fs lib is included?
bool Validator_number_is_dir      

bool Validator_number_is_file     

*/

#undef ARG_VALIDATORS_DEFAULT_CHECKS
