!!! This file is unfinished and potentially outdated !!!


## Specify_arg

```c
void Specify_arg(struct S_ArgsInfo *out_arg_info, bool default_arg, 
                 char *arg_name, char *shorthand /* <-may be null */, 
                 unsigned char param_count, char* help_text, 
                 char *help_text_detailed /* <-may be null*/, 
                 unsigned short validator_count, 
                 struct S_ArgValidator **validators
                 );
```

This function is here to help you fill out an S_ArgsInfo struct.  
you may find more details in strucdoc.md

this function mainly directly pases the values to S_ArgsInfo
all members not listed in here will be set to zero, 
like m_finish_parsing_writeback, m_Finish_parsing, m_finish_parsing_writeback
and m_nextArgsinfo.  


help_text_detailed may be null here, even though its not allowed to be null in 
S_ArgsInfo. this is because if help_text_detailed is null in this function,
it will be set to help_text by pointing to it.  
!!! if you are using malloc, keep this in mind!!!  
  
there are optional null checks if ARGCONF_SKIP_NULL_CHECKS is disabled.


## add_arg

```c
void add_arg(struct S_ArgsInfo *out_arg_info_parrent, 
            struct S_ArgsInfo *out_arg_info_child
            );
```

adds an argument specification to the linked list.

out_arg_info_parrent will be the linked list you want to add to.  
you may specify the head, the last node, or anything in between.  
add_arg will traverse the list of out_arg_info_parrent until it finds a null,
then it will replace the null with out_arg_info_child to add it to the 
linked list.  
  
there are optional null checks if ARGCONF_SKIP_NULL_CHECKS is disabled.  
but it is assumed that all values within args_info are valid.  
out_arg_info_child may be null, but that would be pointless.  


## Parse_args

todo

## m_Finish_parsing

todo
start + length will always be in bound, checked by Parse_args

## m_Validator

todo
start + length will always be in bound, checked by Parse_args


## Print_help
```c
void Print_help(struct S_ArgsInfo *args_info) ; 
```
prints help for the current argument using m_helpTextDetailed.  
adds a new line to the end.

there are optional null checks if ARGCONF_SKIP_NULL_CHECKS is disabled.  
but it is assumed that all values within args_info are valid.


## Print_help_all
```c
void Print_help_all(struct S_ArgsInfo *args_info); 
```

prints help for all args in the linked list using m_helpText.  
adds a new line for each argument, and adds one at the end.

there are optional null checks if ARGCONF_SKIP_NULL_CHECKS is disabled.  
but it is assumed that all values within args_info are valid.

