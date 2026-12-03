#ifndef ARGPARSE2_H
#define ARGPARSE2_H  
/*
    this_format   for localvars
    m_thisFormat  for members
    S_ThisFormat  for stucts
    E_ThisFormat  for enums
    THIS_FORMAT   for constants and enum values.
    This_format   for functions
    m_This_format for function members
*/

#ifndef testing
#include "argpconf.h"
#else
#include "testing/argpconf.h"
#endif

#include <stddef.h>

/*will be incremented with every breaking change. the plan is to never change it
after it goes to version 1 for the release*/
#define ARGPARSE2_VERSION_MAJOR 0

/*honestly I will never use them, but I will update them after the first release*/
#define ARGPARSE2_VERSION_MINOR 0
#define ARGPARSE2_VERSION_PATCH 0

#ifdef ARGCONF_HAS_BOOL_IMPLEMENTATION
#include ARGCONF_BOOL_DEFINITION_HEADER
#else

typedef unsigned char bool;
#define true 1
#define false 0
#endif

#ifdef ARGCONF_USE_INT_H
#include ARGCONF_INT_H_PATH
#endif

extern char global_argpars2_error; /* if non-zero, then any kind of error has 
                                      occured. there are no error ids.
                                      error messages are printed by argpars2.c*/

/* reserved types may be renamed in future versions. this file will never have 
less than 5 custom types specified. thise enum will only be appended
or resevered parts will be renamed */
enum E_ArgLimitType{
    ARGLIMIT_TYPE_INT,
    ARGLIMIT_TYPE_UINT,
    ARGLIMIT_TYPE_FLOAT,
    ARGLIMIT_TYPE_STRING_LENGTH,
    ARGLIMIT_TYPE_RESERVED_1, ARGLIMIT_TYPE_RESERVED_2, ARGLIMIT_TYPE_RESERVED_3, 
    ARGLIMIT_TYPE_RESERVED_4, ARGLIMIT_TYPE_RESERVED_5, ARGLIMIT_TYPE_RESERVED_6, 
    ARGLIMIT_TYPE_RESERVED_7, ARGLIMIT_TYPE_RESERVED_8, ARGLIMIT_TYPE_RESERVED_9, 
    ARGLIMIT_TYPE_RESERVED_10, ARGLIMIT_TYPE_RESERVED_11, 
    ARGLIMIT_TYPE_RESERVED_12, ARGLIMIT_TYPE_RESERVED_13, 
    ARGLIMIT_TYPE_RESERVED_14, ARGLIMIT_TYPE_RESERVED_15, 
    ARGLIMIT_TYPE_RESERVED_16, ARGLIMIT_TYPE_RESERVED_17, 
    ARGLIMIT_TYPE_RESERVED_18, ARGLIMIT_TYPE_RESERVED_19, 
    ARGLIMIT_TYPE_RESERVED_20,
    ARGLIMIT_TYPE_CUSTOM_1, ARGLIMIT_TYPE_CUSTOM_2, ARGLIMIT_TYPE_CUSTOM_3, 
    ARGLIMIT_TYPE_CUSTOM_4, ARGLIMIT_TYPE_CUSTOM_5
};

struct S_ArgsInfo;

struct S_ArgLimit{
    void const *m_data; /* Arg_convert_data_to_l might help or the ul version */
    char *(*m_Limit_printer) /* function pointer may be null */
          (
            struct S_ArgLimit const * const this,
            char *write_buffer,
            size_t const write_buffer_size
          ); 
    
    unsigned short m_dataSize;   /* how many bytes is a single element  */
    unsigned short m_dataLength; /* how many elements there are 
                                   (like the size of a string),         */
    unsigned short m_type;       /* uses E_ArgLimitType enum            */    
};

struct S_ArgValidator{ 
    struct S_ArgLimit *m_argLimit; /* may be null */

    /* start = index in argv. lenght = how many params there are*/
    bool (*m_Validator)
         (
            unsigned short const start, 
            unsigned char const length, 
            char const * const argv[],
            struct S_ArgLimit const * const arg_limit /* <-may be null*/,
            struct S_ArgsInfo const * const /* only needed for error printing*/,
            char const * error_string
         );
    char const *m_errorMessage;   /* set this to any string to override the
                                     default error message.                  */
};

struct S_ArgsInfo{
    /* may only be null if m_validatorCount is zero */
    struct S_ArgValidator **m_validators;

    /* may be null to show the end of the list. */
    struct S_ArgsInfo *m_nextArgsinfo;   

    /* may be null, can be used by m_Finish_parsing to write data anywhere, 
    like writeing back to a bool to save a flag */
    void *m_finish_parsing_writeback;   

    /* may be null. this is executed at the end of parsing,
      every thing was validated, and now the results may need to be saved
      or written back somehow. */
    bool (*m_Finish_parsing)
         (struct S_ArgsInfo *this, unsigned short start,
          unsigned char length, char const *argv[]
          ); 
                                         

    char *m_argName;
    char *m_shorthand;        /* may be null, must be shorter than  m_argName*/
    char *m_helpText;
    char *m_helpTextDetailed;    /* may be set to m_helpText, but never null */
    unsigned short m_validatorCount;

    /* size in bytes for m_finish_parsing_writeback*/
    unsigned char m_finish_parsing_writeback_size; 
                                         
    unsigned char m_paramCount;
    bool m_defaultArg;
};

/* %n = argName, %s = short arg name, %0 = the arg name the user used, 
   %L = limit (uses Limit_printer), %1 = the first parameter the user entered,
   %2 or more, will continue this pattern up to 9) %% = %*/
void Print_errorstring(
            struct S_ArgsInfo const *args_info, 
            char const *error_string,
            struct S_ArgLimit const *arg_limit,
            unsigned short const start, 
            unsigned char const length, 
            char const * const argv[]
);  
                                                                                                            

/* sets specieifed varibles into the S_ArgsInfo. all other values are set to 0*/
/* help_text_detailed can be null here, since this is a wrapper. 
if help_text_detailed is null, the struct will have help_text_detailed point at 
help_text. writeback and finish functions are set to null by default.*/
void Specify_arg(struct S_ArgsInfo *out_arg_info, bool default_arg, 
                 char *arg_name,    char *shorthand /* <-may be null */, 
                unsigned char param_count, char* help_text, 
                char *help_text_detailed /* <-may be null*/,
                unsigned short validator_count, 
                struct S_ArgValidator **validators
                ); 

/* adds an argument to a linked list of arguments. 
parrent can point at any part of the linked list. it will only overwrite null!
you are expected to not fuck up with out_arg_info_child, if you make loops,
its your fault. just try not to build weird loops by adding an already existing
part of the linked list to the end of the linked list.
*/
void add_arg(struct S_ArgsInfo *out_arg_info_parrent, 
             struct S_ArgsInfo *out_arg_info_child
             );


/* notes: repeated args will call m_Finish_parsing multiple times, likely 
loeading to overwrites to occur, so likely only the last param will count*/
/* retuns false if any m_Validator or any m_Finish_parsing calls fail. 
otherwhise returns true*/
bool Parse_args(
    struct S_ArgsInfo *args_info,
    unsigned int const argc,
    char const *argv[]
);


/*argsinfo is a list, so we can print all help text in the list*/
void Print_help_all(struct S_ArgsInfo *args_info); 

/* will print detailed help for only one arg */
void Print_help(struct S_ArgsInfo *args_info) ;    

signed long   Arg_convert_data_to_l( struct S_ArgLimit const * arg_limit);
unsigned long     Arg_convert_data_to_ul(struct S_ArgLimit const * arg_limit);

/* limit helpers */

#ifndef ARGCONF_NO_NORMAL_TYPE_HELPERS

struct S_ArgLimit* Arg_create_ulong_limit 
    (struct S_ArgLimit *arg_limit, unsigned long  const * limit);
struct S_ArgLimit* Arg_create_uint_limit  
    (struct S_ArgLimit *arg_limit, unsigned int   const * limit);
struct S_ArgLimit* Arg_create_ushort_limit
    (struct S_ArgLimit *arg_limit, unsigned short const * limit);
struct S_ArgLimit* Arg_create_uchar_limit 
    (struct S_ArgLimit *arg_limit, unsigned char  const * limit);

struct S_ArgLimit* Arg_create_long_limit  
    (struct S_ArgLimit *arg_limit, long      const * limit);
struct S_ArgLimit* Arg_create_int_limit   
    (struct S_ArgLimit *arg_limit, int       const * limit);
struct S_ArgLimit* Arg_create_short_limit 
    (struct S_ArgLimit *arg_limit, short     const * limit);
struct S_ArgLimit* Arg_create_char_limit  
    (struct S_ArgLimit *arg_limit, char      const * limit);

#endif

#ifdef ARGCONF_USE_INT_H

struct S_ArgLimit* Arg_create_uint32_limit
    (struct S_ArgLimit *arg_limit, uint32 const * limit);
struct S_ArgLimit* Arg_create_uint16_limit
    (struct S_ArgLimit *arg_limit, uint16 const * limit);
struct S_ArgLimit* Arg_create_uint8_limit 
    (struct S_ArgLimit *arg_limit, uint8  const * limit);

struct S_ArgLimit* Arg_create_int32_limit 
    (struct S_ArgLimit *arg_limit, int32  const * limit);
struct S_ArgLimit* Arg_create_int16_limit 
    (struct S_ArgLimit *arg_limit, int16  const * limit);
struct S_ArgLimit* Arg_create_int8_limit  
    (struct S_ArgLimit *arg_limit, int8   const * limit);

#endif


/* writeback helpers*/


#ifndef ARGCONF_NO_NORMAL_TYPE_HELPERS

void Arg_add_ulong_writeback (struct S_ArgsInfo *arg_info, unsigned long  *writeback);
void Arg_add_uint_writeback  (struct S_ArgsInfo *arg_info, unsigned int   *writeback);
void Arg_add_ushort_writeback(struct S_ArgsInfo *arg_info, unsigned short *writeback);
void Arg_add_uchar_writeback (struct S_ArgsInfo *arg_info, unsigned char  *writeback);

void Arg_add_long_writeback  (struct S_ArgsInfo *arg_info, long  *writeback);
void Arg_add_int_writeback   (struct S_ArgsInfo *arg_info, int   *writeback);
void Arg_add_short_writeback (struct S_ArgsInfo *arg_info, short *writeback);
void Arg_add_char_writeback  (struct S_ArgsInfo *arg_info, char  *writeback);
#endif

#ifdef ARGCONF_USE_INT_H
void Arg_add_uint32_writeback(struct S_ArgsInfo *arg_info,uint32 *writeback);
void Arg_add_uint16_writeback(struct S_ArgsInfo *arg_info,uint16 *writeback);
void Arg_add_uint8_writeback (struct S_ArgsInfo *arg_info,uint8  *writeback);

void Arg_add_int32_writeback (struct S_ArgsInfo *arg_info,int32  *writeback);
void Arg_add_int16_writeback (struct S_ArgsInfo *arg_info,int16  *writeback);
void Arg_add_int8_writeback  (struct S_ArgsInfo *arg_info,int8   *writeback);
#endif


/* ## m_Limit_printer implementations ## */

/*
    REMINDER: THESE ONLY CHECK THE FIRST PARAMETER OF AN ARG!
    if you want different behavior just write your own.
*/

/* for numbers of type long or smaller (can handle arrays) */
char * Limit_printer_numbers_l(
        struct S_ArgLimit const * const this,
        char *write_buffer, 
        size_t const write_buffer_size
    );

/* for numbers of type unsigned long or smaller (can handle arrays)*/
char * Limit_printer_numbers_ul(
        struct S_ArgLimit const * const this,
        char *write_buffer, 
        size_t const write_buffer_size
    ); 

/* ##m_Validator implementations ##*/

bool Validator_signed_number_smaller_than   (
            unsigned short const start, 
            unsigned char const length, 
            char const * const argv[],
            struct S_ArgLimit const * const arg_limit /* <-may be null*/,
            struct S_ArgsInfo const * const args_info,
                                /* ^ should be set, but may be null in tests*/
            char const * error_string /* <-may be null*/
         );

bool Validator_signed_number_bigger_than    (
            unsigned short const start, 
            unsigned char const length, 
            char const * const argv[],
            struct S_ArgLimit const * const arg_limit /* <-may be null*/,
            struct S_ArgsInfo const * const args_info,
                                /* ^ should be set, but may be null in tests*/
            char const * error_string /* <-may be null*/
         );

bool Validator_unsigned_number_smaller_than   (
            unsigned short const start, 
            unsigned char const length, 
            char const * const argv[],
            struct S_ArgLimit const * const arg_limit /* <-may be null*/,
            struct S_ArgsInfo const * const args_info,
                                /* ^ should be set, but may be null in tests*/
            char const * error_string /* <-may be null*/
         );

bool Validator_unsigned_number_bigger_than    (
            unsigned short const start, 
            unsigned char const length, 
            char const * const argv[],
            struct S_ArgLimit const * const arg_limit /* <-may be null*/,
            struct S_ArgsInfo const * const args_info,
                                /* ^ should be set, but may be null in tests*/
            char const * error_string /* <-may be null*/
         );

bool Validator_number_non_zero       (
            unsigned short const start, 
            unsigned char const length, 
            char const * const argv[],
            struct S_ArgLimit const * const arg_limit /* <-may be null*/,
            struct S_ArgsInfo const * const args_info,
                                /* ^ should be set, but may be null in tests*/
            char const * error_string /* <-may be null*/
         );

bool Validator_stringlen_bigger_than (
            unsigned short const start, 
            unsigned char const length, 
            char const * const argv[],
            struct S_ArgLimit const * const arg_limit /* <-may be null*/,
            struct S_ArgsInfo const * const args_info,
                                /* ^ should be set, but may be null in tests*/
            char const * error_string /* <-may be null*/
         );

bool Validator_stringlen_shorter_than(
            unsigned short const start, 
            unsigned char const length, 
            char const * const argv[],
            struct S_ArgLimit const * const arg_limit /* <-may be null*/,
            struct S_ArgsInfo const * const args_info,
                                /* ^ should be set, but may be null in tests*/
            char const * error_string /* <-may be null*/
         );

/* todo: maybe only implement those if my custom cross platform fs lib is included?
bool Validator_number_is_dir
bool Validator_number_is_file
*/




/* ## m_Finish_parsing implementations ##*/
bool Finish_parsing_number_writeback_char (struct S_ArgsInfo *arg_info,
 unsigned short start, unsigned char length, char *argv[]);

bool Finish_parsing_number_writeback_short(struct S_ArgsInfo *arg_info,
 unsigned short start, unsigned char length, char *argv[]);

bool Finish_parsing_number_writeback_int  (struct S_ArgsInfo *arg_info,
 unsigned short start, unsigned char length, char *argv[]);

bool Finish_parsing_number_writeback_long (struct S_ArgsInfo *arg_info,
 unsigned short start, unsigned char length, char *argv[]);

#ifdef ARGCONF_USE_INT_H
bool Finish_parsing_number_writeback_int8 (struct S_ArgsInfo *arg_info,
 unsigned short start, unsigned char length, char *argv[]); 

bool Finish_parsing_number_writeback_int16(struct S_ArgsInfo *arg_info,
 unsigned short start, unsigned char length, char *argv[]); 

bool Finish_parsing_number_writeback_int32(struct S_ArgsInfo *arg_info,
 unsigned short start, unsigned char length, char *argv[]); 
#endif

#endif
