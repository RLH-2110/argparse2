#include "argpars2.h"
#include <stdio.h>
#include <string.h>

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
        puts("Specify_arg NULL error!");
        return;
    }

    if (validators == 0 && validator_count != 0){
        puts("Specify_arg Validator is null despite validator_count set!");
        return;
    }
    for (i = 0; i < validator_count;i++){
        if (validators[i] == 0){
            puts("Specify_arg Validator in list is null!");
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
parrent can point at any part of the linked list. it will only overwrite null!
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
        puts("add_arg NULL error!");
        return;
    }
    #endif

    while(out_arg_info_parrent->m_nextArgsinfo != 0)
        out_arg_info_parrent = out_arg_info_parrent->m_nextArgsinfo;

    out_arg_info_parrent->m_nextArgsinfo = out_arg_info_child;
}

/*internal function to handle found arguments*/
bool Handle_found_arg(
    unsigned int argc,char *argv[],struct S_ArgsInfo *args_info, 
    size_t argv_index
    )
{
    unsigned char length;
    size_t i;
    bool return_value;

    length = args_info->m_paramCount;

    /* bounds check */
    if (argv_index+length >= argc){
        puts("Error: not enough arguments!");
        Print_help(args_info);
        return false;
    }


    /* execute validators */
    for (i = 0; i < args_info->m_validatorCount; i++){
        return_value = args_info->m_validators[i]->m_Validator
        (
            argv_index, length, argv, 
            args_info->m_validators[i]->m_argLimit,
            args_info->m_validators[i]->m_errorString
        );
        if (return_value == false)
            return false;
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
    ARG_PARSE_STATE_FOUND_ARG,
};


bool Parse_args(struct S_ArgsInfo *args_info, unsigned int argc, char *argv[])
{
    #ifndef ARGCONF_SKIP_NULL_CHECKS
    if (args_info == 0) 
    {
        puts("Parse_args NULL error!");
        return false;
    }
    #endif

   
    struct S_ArgsInfo *head;
    size_t argv_index;
    size_t str_index;
    size_t curr_str_length;
    size_t argsinfo_str_length;
    size_t argsinfo_str_length_shorthand;
    bool shorthand_fail;
    enum E_ArgvParseState state;
    bool return_value;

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
                    puts("Parse_args error! shorthand is longer than main name!"
                         " the code assumes the shorthand to be shorter.");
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
                    return false;
                }

                state = ARG_PARSE_STATE_SETUP;
                break;



            case ARG_PARSE_STATE_FOUND_ARG:

                return_value = Handle_found_arg(argc,argv,args_info,argv_index);
                if (return_value == false)
                    return false;

                str_index = 0;
                argv_index++;
                
                args_info = head;

                state = ARG_PARSE_STATE_SETUP;
                continue;

            default:
                puts("Parse_args reached unreachable code!");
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
        puts("Print_help_all NULL error!");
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
        puts("Print_help NULL error!");
        return;
    }
    #endif

    puts("usage:");
    puts(args_info->m_helpTextDetailed);
} 
