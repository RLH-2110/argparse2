#include "argpars2.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <errno.h>
#include <stddef.h>

char global_argpars2_error = 0;    /* if non-zero, then any kind of error has 
                                      occured. there are no error ids.
                                      error messages are printed by argpars2.c*/

/* sets specieifed varibles into the S_ArgsInfo. all other values are set to 0*/
/* help_text_detailed can be null here, since this is a wrapper.
 if help_text_detailed is null, the struct will have help_text_detailed point at
  help_text. writeback and finish functions are set to null by default.*/
void Specify_arg(struct S_ArgsInfo *out_arg_info, bool default_arg, 
                 char *arg_name, char *shorthand /* <-may be null */, 
                 unsigned char param_count, char* help_text, 
                 char *help_text_detailed /* <-may be null*/, 
                 unsigned short validator_count, 
                 struct S_ArgValidator *validators[]
                 )

{

    #ifndef ARGCONF_SKIP_NULL_CHECKS
    size_t i;
    if (
        out_arg_info == 0 ||
        arg_name     == 0 ||
        help_text    == 0    
       )
    {
        fputs("Specify_arg NULL error!\n",stderr);
        global_argpars2_error = 1;
        return;
    }

    if (validators == 0 && validator_count != 0){
        fputs("Specify_arg Validator is null despite validator_count set!\n",stderr);
        global_argpars2_error = 1;
        return;
    }
    for (i = 0; i < validator_count;i++){
        if (validators[i] == 0){
            fputs("Specify_arg Validator in list is null!\n",stderr);
            global_argpars2_error = 1;
            return;
        }
    }
    #endif

    out_arg_info->m_defaultArg = default_arg;
    out_arg_info->m_argName    = arg_name;
    out_arg_info->m_shorthand  = shorthand;
    out_arg_info->m_paramCount = param_count;


    out_arg_info->m_helpText   = help_text;

    if (help_text_detailed == 0){
        out_arg_info->m_helpTextDetailed = help_text;
    }else{
        out_arg_info->m_helpTextDetailed = help_text_detailed;
    }
    
    out_arg_info->m_validatorCount = validator_count;
    out_arg_info->m_validators     = validators;

    out_arg_info->m_Finish_parsing                = 0;
    out_arg_info->m_finish_parsing_writeback      = 0;
    out_arg_info->m_nextArgsinfo                  = 0;
    out_arg_info->m_finish_parsing_writeback_size = 0;

}


/* adds an argument to a linked list of arguments. 
parrent can point at any part of the linked list, 
it will walk down and only overwrite null!

you are expected to not fuck up with out_arg_info_child, if you make loops,
its your fault. just try not to build weird loops by adding an already existing
part of the linked list to the end of the linked list.
*/
void add_arg(struct S_ArgsInfo *out_arg_info_parrent, 
            struct S_ArgsInfo *out_arg_info_child
            )
{

    #ifndef ARGCONF_SKIP_NULL_CHECKS
    if (out_arg_info_parrent == 0)
    {
        fputs("add_arg NULL error!\n",stderr);
        global_argpars2_error = 1;
        return;
    }
    #endif

    while(out_arg_info_parrent->m_nextArgsinfo != 0)
        out_arg_info_parrent = out_arg_info_parrent->m_nextArgsinfo;

    out_arg_info_parrent->m_nextArgsinfo = out_arg_info_child;
}

/*internal function to handle found arguments*/
bool Handle_found_arg(
    unsigned int argc,char const *argv[],struct S_ArgsInfo *args_info, 
    size_t argv_index
    )
{
    unsigned char length;
    size_t i;
    bool return_value;

    length = args_info->m_paramCount;

    /* bounds check */
    if (argv_index+length >= argc){
        fputs("Error: not enough arguments!\n",stderr);
        global_argpars2_error = 1;
        Print_help(args_info);
        return false;
    }


    /* execute validators */
    for (i = 0; i < args_info->m_validatorCount; i++){

        return_value = args_info->m_validators[i]->m_Validator
        (
            argv_index, length, argv, 
            args_info->m_validators[i]->m_argLimit,
            args_info,
            args_info->m_validators[i]->m_errorMessage
        );
        if (return_value == false){
            return false;
        }
    }

    /* execute finish function */
    if (args_info->m_Finish_parsing != 0){
        return args_info->m_Finish_parsing(args_info, argv_index, length, argv);
    } 

    return true;
}

enum E_ArgvParseState{
    ARG_PARSE_STATE_SETUP,
    ARG_PARSE_STATE_STRCMP,
    ARG_PARSE_STATE_NEXT_ARGINFO,
    ARG_PARSE_STATE_FOUND_ARG
};


bool Parse_args(
    struct S_ArgsInfo *args_info,
    unsigned int const argc,
    char const *argv[]
)
{
    struct S_ArgsInfo *head;
    size_t argv_index;
    size_t str_index;
    size_t curr_str_length;
    size_t argsinfo_str_length;
    size_t argsinfo_str_length_shorthand;
    bool shorthand_fail;
    enum E_ArgvParseState state;
    bool return_value;

    #ifndef ARGCONF_SKIP_NULL_CHECKS
    if (args_info == 0 || argv == 0) 
    {
        fputs("Parse_args NULL error!\n",stderr);
        global_argpars2_error = 1;
        return false;
    }
    #endif

    argv_index = 1;
    str_index = 0;
    head = args_info;

    state = ARG_PARSE_STATE_SETUP;
    while (argv_index < argc){

        /* todo maybe add null checks for the struct contents?*/

        switch(state)
        {



            case ARG_PARSE_STATE_SETUP:
                shorthand_fail = false;
                curr_str_length = strlen(argv[argv_index]);
                argsinfo_str_length = strlen(args_info->m_argName);

                if (args_info->m_shorthand != 0)
                    argsinfo_str_length_shorthand = 
                                                strlen(args_info->m_shorthand);
                else 
                    shorthand_fail = true;

                if (argsinfo_str_length_shorthand > argsinfo_str_length){
                    fputs("Parse_args error! shorthand is longer than main name!"
                         " the code assumes the shorthand to be shorter.\n",stderr);
                    global_argpars2_error = 1;
                    return false;
                }
                
                state = ARG_PARSE_STATE_STRCMP;
                break;



            case ARG_PARSE_STATE_STRCMP:
                if (str_index >= curr_str_length){ 
                    /* argument is longer */
                    state = ARG_PARSE_STATE_NEXT_ARGINFO;
                    break;
                }

                /* check shorthand */
                if (shorthand_fail == false){

                    if (str_index < argsinfo_str_length_shorthand)
                    {
                        if  (
                            argv[argv_index][str_index] !=
                            args_info->m_shorthand[str_index]
                            )
                        {
                            shorthand_fail = true;
                        }


                        /* if the shorthand deviates from the full name*/
                        if  (
                            args_info->m_shorthand[str_index] !=
                            args_info->m_argName[str_index]
                            )
                        {
                            str_index++;
                            break;
                        }

                    }else{
                        /* if we got here, all characers matched */
                        state = ARG_PARSE_STATE_FOUND_ARG;
                        break;
                        
                    }

                }

                /* check main arg*/
                if (str_index < argsinfo_str_length){
                    if  (
                        argv[argv_index][str_index] != 
                        args_info->m_argName[str_index]
                        )
                    {
                        /* not a match */
                        state = ARG_PARSE_STATE_NEXT_ARGINFO;
                        break;
                    }
                    str_index++;
                    break;
                }else{
                    /* if we got here, all characers matched */
                    state = ARG_PARSE_STATE_FOUND_ARG;
                    break;
                }



            case ARG_PARSE_STATE_NEXT_ARGINFO:
                args_info = args_info->m_nextArgsinfo;
                str_index = 0;

                if (args_info == 0){ /* param matches no known argument */
                    Print_help_all(head);
                    global_argpars2_error = 1;
                    return false;
                }

                state = ARG_PARSE_STATE_SETUP;
                break;



            case ARG_PARSE_STATE_FOUND_ARG:

                return_value = Handle_found_arg(argc,argv,args_info,argv_index);
                if (return_value == false)
                    return false; /* global_argpars2_error already set */

                str_index = 0;
                argv_index++; /* maybe bug, check later with tests */
                
                args_info = head;

                state = ARG_PARSE_STATE_SETUP;
                continue;

            default:
                fputs("Parse_args reached unreachable code!\n",stderr);
                global_argpars2_error = 1;
                return false;

        }
       
    }


    return true;
}


/*argsinfo is a list, so we can print all help text in the list*/
void Print_help_all(struct S_ArgsInfo *args_info){

    #ifndef ARGCONF_SKIP_NULL_CHECKS
    if (args_info == 0)
    {
        fputs("Print_help_all NULL error!\n",stderr);
        global_argpars2_error = 1;
        return;
    }
    #endif

    while (args_info != 0){
        puts("usage:");
        puts(args_info->m_helpText);
        args_info = args_info->m_nextArgsinfo;
    }
}

/* will print detailed help for only one arg */
void Print_help(struct S_ArgsInfo *args_info){

    #ifndef ARGCONF_SKIP_NULL_CHECKS
    if (args_info == 0)
    {
        fputs("Print_help NULL error!\n",stderr);
        global_argpars2_error = 1;
        return;
    }
    #endif

    puts("usage:");
    puts(args_info->m_helpTextDetailed);
} 

/* internal functions for copying strings */
/* 
    str_destination: buffer from caller where the string will be copied into
    str_source: where we copy from
    desination_index:
         where to start writing in str_destination,
         will be updated by callee, adding how many bytes where written
    destination_limit: total size of str_destination

    DOES NOT WRITE NULL! EXCEPT IN ONE ERROR CASE FOR DEBUG PRINTING!
*/
void Handle_copy_string(char *str_destination, char const * const str_source, 
                        size_t *desination_index, size_t const destination_limit)
{

    size_t local_index;
    size_t end_index;
    size_t source_index;
    size_t source_len;

    #ifndef ARGCONF_SKIP_NULL_CHECKS
    if (str_destination == 0 || str_source == 0 || desination_index == 0)
    {
        fputs("Handle_copy_string NULL error!\n",stderr);
        global_argpars2_error = 1;
        return;
    }
    #endif

    source_len = strlen(str_source);
    local_index = *desination_index;
    end_index = local_index + source_len;
    

    /* verify if in bounds */
    if (end_index >= destination_limit){

        global_argpars2_error = 1;
        fputs("Print_errorstring error! "
             "Not enough memory allocated for error strings!\n",stderr);
        
        if (destination_limit > local_index){/* try to terminate string at least*/
            str_destination[local_index] = 0;
            (*desination_index)++;
        }
        else{
            fputs("Print_errorstring error! Can't insert 0 terminator!\n",stderr);
        }
        return;
    }

    source_index = 0;
    while (local_index < end_index){
        str_destination[local_index] = str_source[source_index];
        local_index++; 
        source_index++;
    }

    *desination_index = local_index;

}

/* %n = argName, %s = short arg name, %0 = the arg name the user used, 
   %L = limit (uses Limit_printer), %1 = the first parameter the user entered,
   %2 or more, will continue this pattern up to 9) %% = % */
void Print_errorstring(
            struct S_ArgsInfo   const *args_info, 
            char                const *error_string,
            struct S_ArgLimit   const *arg_limit,
            unsigned short      const  start, 
            unsigned char       const  length, 
            char                const * const argv[]
)
{

    char str_buffer[ARGCONF_ERRORSTRING_BUFFER_SIZE];
    size_t error_string_index;
    size_t buffer_index;
    size_t error_string_len;
    size_t parameter_offet;

    #ifndef ARGCONF_SKIP_NULL_CHECKS
    if (args_info == 0 || error_string == 0)
    {
        fputs("Print_errorstring NULL error!\n",stderr);
        global_argpars2_error = 1;
        return;
    }
    #endif

    error_string_len = strlen(error_string);
    str_buffer[0] = 0; /* in case the loop is skipped */

    while (
        error_string_index < error_string_len || 
        buffer_index < ARGCONF_ERRORSTRING_BUFFER_SIZE
        )
    {

        /* null bye at exit loop */
        if (error_string[error_string_index] == 0){
            str_buffer[buffer_index] = 0;
            break;
        }

        /* copy normal text */
        if (error_string[error_string_index] != '%'){
            str_buffer[buffer_index] = error_string[error_string_index];
            buffer_index++;
            error_string_index++;
            continue;
        }

        /* handle % */
        error_string_index++;

        /* oops the sting ends here */
        if (error_string_index > error_string_len){
            fputs("Print_errorstring format error! single % at the end\n",stderr); 
            global_argpars2_error = 1;
            str_buffer[buffer_index] = 0;
            break;
        }

        switch (error_string[error_string_index])
        {

            case '%':
                str_buffer[buffer_index] = '%'; 
                buffer_index++;
                error_string_index++;
                break;


            case 'n':
                JMP_SHORTHAND_NULL:
                Handle_copy_string(
                    str_buffer,args_info->m_argName,
                    &buffer_index,ARGCONF_ERRORSTRING_BUFFER_SIZE
                );
                error_string_index++;
                break;


            case 's':
                if (args_info->m_shorthand == NULL)
                    goto JMP_SHORTHAND_NULL;
                
                Handle_copy_string(
                    str_buffer,args_info->m_shorthand,
                    &buffer_index,ARGCONF_ERRORSTRING_BUFFER_SIZE
                );
                error_string_index++;
                break;


            case 'L':
                if (arg_limit->m_Limit_printer != 0)
                {

                    char limit_buffer[ARGCONF_LIMITPRINT_BUFFER_SIZE];
                    Handle_copy_string(
                        str_buffer,
                        arg_limit->m_Limit_printer( /* looks wrong */
                            arg_limit,
                            limit_buffer,
                            ARGCONF_LIMITPRINT_BUFFER_SIZE
                        ),
                        &buffer_index,ARGCONF_ERRORSTRING_BUFFER_SIZE
                    ); 
                }else{
                    fputs("Print_errorstring error: m_Limit_printer unset!\n",stderr);
                    global_argpars2_error = 1;
                }
                error_string_index++;
                break;


            default:

                parameter_offet = strtol(error_string + error_string_index,0,10);

                /* idk what this does anymore, doesnt work so comment out and
                   check with tests later ore reason about it later.
                */
                /*if (parameter_offet != ARG_PARSE_PARAM_OFFSET_INVALD)
                {*/
                    if (parameter_offet >= length){
                        fputs("Print_errorstring format error! "
                             "Parameter out of bounds!\n",stderr);
                        global_argpars2_error = 1;
                        break;
                    }

                    Handle_copy_string(
                        str_buffer, argv[start + parameter_offet],
                        &buffer_index,ARGCONF_ERRORSTRING_BUFFER_SIZE
                    );

                /*}else{
                    puts("Print_errorstring format error! invalid format"
                         "(formats are case sensitive)");
                    global_argpars2_error = 1;
                }*/
                break;
        }
    }

#ifdef ARGV_TESTING
    fputs(str_buffer,stderr);
#else
    fputs(str_buffer,stdout);
#endif

}


signed long Arg_convert_data_to_l(struct S_ArgLimit const * arg_limit){

#ifndef ARGCONF_SKIP_TYPE_CHECKS
    if (arg_limit->m_type != ARGLIMIT_TYPE_INT){
        fputs("Arg_convert_data_to_l type error!",stderr);     
        global_argpars2_error = 1;                                          
        return 0;                
    }
#endif


    if (arg_limit->m_dataSize      == sizeof(signed char)) {
        return *((signed char  const *)(arg_limit->m_data));
    }
    else if (arg_limit->m_dataSize == sizeof(signed short)) {
        return *((signed short const *)(arg_limit->m_data));
    }
    else if (arg_limit->m_dataSize == sizeof(signed int)) {
        return *((signed int   const *)(arg_limit->m_data));
    }
    else if (arg_limit->m_dataSize == sizeof(signed long)) {
        return *((signed long  const *)(arg_limit->m_data));
    }
    else {
        fputs("Arg_convert_data_to_l unsupported integer size!",stderr);     
        global_argpars2_error = 1;                    
        return 0;
    }
}

unsigned long Arg_convert_data_to_ul(struct S_ArgLimit const * arg_limit){

#ifndef ARGCONF_SKIP_TYPE_CHECKS
    if (arg_limit->m_type != ARGLIMIT_TYPE_UINT){
        fputs("Arg_convert_data_to_ul type error!",stderr);     
        global_argpars2_error = 1;                                          
        return 0;                
    }
#endif

    if (arg_limit->m_dataSize      == sizeof(unsigned char)) {
        return *((unsigned char  const *)(arg_limit->m_data));
    }
    else if (arg_limit->m_dataSize == sizeof(unsigned short)) {
        return *((unsigned short const *)(arg_limit->m_data));
    }
    else if (arg_limit->m_dataSize == sizeof(unsigned int)) {
        return *((unsigned int   const *)(arg_limit->m_data));
    }
    else if (arg_limit->m_dataSize == sizeof(unsigned long)) {
        return *((unsigned long  const *)(arg_limit->m_data));
    }
    else {
        fputs("Arg_convert_data_to_ul unsupported integer size!",stderr);     
        global_argpars2_error = 1;                    
        return 0;
    }
}



/* include helpers (seperate files but just copy pasted into here)*/
#include "helpers/finparse.c"   /* finish parse   */
#include "helpers/limit.c"      /* create limit   */
/*#include "helpers/writebac.c"*/   /* writebacks     */
#include "helpers/limprint.c"   /* limit printers */
#include "helpers/validate.c"   /* validators     */
