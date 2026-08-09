#include "argpars2.h"
#include <stdio.h>

/* sets specieifed varibles into the S_ArgsInfo. all other values are set to 0*/
/* help_text_detailed can be null here, since this is a wrapper.
 if help_text_detailed is null, the struct will have help_text_detailed point at
  help_text. writeback and finish functions are set to null by default.*/
void Specify_arg(struct S_ArgsInfo *out_arg_info, bool default_arg, 
                 char *arg_name, char *shorthand /* <-may be null */, 
                 unsigned char param_count, char* help_text, 
                 char *help_text_detailed /* <-may be null*/, 
                 unsigned short validator_count, 
                 struct S_ArgValidator *validators
                 )

{

    #ifndef ARGCONF_SKIP_NULL_CHECKS
    if (
        out_arg_info == 0 ||
        arg_name == 0     ||
        help_text == 0    
       )
    {
        puts("Specify_arg NULL error!");
        return;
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
