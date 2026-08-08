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

#include "argpconf.h"
#include <stdarg.h>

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

/* reserved types may be renamed in future versions. this file will never have less than 5 custom types specified. for your own needs you can add, rename or remove them as you like. */
enum E_ArgLimitType{
	ARGLIMIT_TYPE_INT,
	ARGLIMIT_UINT,
	ARGLIMIT_FLOAT,
	ARGLIMIT_STRING_LENGTH,
	ARGLIMIT_RESERVED_1, ARGLIMIT_RESERVED_2, ARGLIMIT_RESERVED_3, ARGLIMIT_RESERVED_4, ARGLIMIT_RESERVED_5, ARGLIMIT_RESERVED_6, ARGLIMIT_RESERVED_7, ARGLIMIT_RESERVED_8, ARGLIMIT_RESERVED_9, ARGLIMIT_RESERVED_10, ARGLIMIT_RESERVED_11, ARGLIMIT_RESERVED_12, ARGLIMIT_RESERVED_13, ARGLIMIT_RESERVED_14, ARGLIMIT_RESERVED_15, ARGLIMIT_RESERVED_16, ARGLIMIT_RESERVED_17, ARGLIMIT_RESERVED_18, ARGLIMIT_RESERVED_19, ARGLIMIT_RESERVED_20,
	ARGLIMIT_CUSTOM_1, ARGLIMIT_CUSTOM_2, ARGLIMIT_CUSTOM_3, ARGLIMIT_CUSTOM_4, ARGLIMIT_CUSTOM_5
};

struct S_ArgLimit{
	char *m_data;
	void (*m_Limit_printer)(char *data, unsigned short data_size, unsigned short data_length); /* may be null */
	unsigned short m_dataSize;   /* how many bytes is a single element                       */
	unsigned short m_dataLength; /* how many elements there are (like the size of a string), */
	unsigned short m_type;       /* uses E_ArgLimitType enum                                 */	
};
/* todo : create helper functions like void Arg_create_uint_limit(struct S_ArgLimit *out_arg_limit,unsigned int limit)  ... */


struct S_ArgValidator{ 
	struct S_ArgLimit m_argLimit; /* may be null */
	bool (*m_Validator)(unsigned short start, unsigned char length, char *argv[], struct S_ArgLimit *arg_limit /* <-may be null*/, char *errorstring);
	char* m_errorString;	
};

struct S_ArgsInfo{
	struct S_ArgValidator *m_validators; /* may only be null if m_validatorCount is zero */
	struct S_ArgsInfo *m_nextArgsinfo;   /* may be null to show the end of the list. may be overwritten later to shorten the list for already parsed arguments*/
	void *m_finish_parsing_writeback;    /* may be null, can be used by m_Finish_parsing to write data anywhere, like writeing back to a bool to save a flag */
	bool (*m_Finish_parsing)(struct S_ArgsInfo *arg_info, unsigned short start, unsigned char length, char *argv[]); 
									     /* may be null. this is executed at the end of parsing, every thing was validated, and now the results may need to be saved or written back somehow. */

	char *m_argName;
	char *m_shorthand;                   /* may be null */
	char *m_helpText;
	char *m_helpTextDetailed;            /* may be set to m_helpText, but never null */
	unsigned short m_validatorCount;
	unsigned char m_finish_parsing_writeback_size; 
	                                     /* size in bytes for m_finish_parsing_writeback*/

	unsigned char m_paramCount;
	bool m_defaultArg;
};

void Print_errorstring(struct S_ArgsInfo *args_info, char *error_string, struct S_ArgLimit *arg_limit);  /*%n = argName, %s = short arg name, %0 = the arg name the user used, %L = limit (uses Limit_printer)
																 										   %1 = the first parameter the user entered, %2 or more, will continue this pattern up to 255) */


void Specify_arg(struct S_ArgsInfo *out_arg_info, bool default_arg,	char *arg_name,	char *shorthand /* <-may be null */, unsigned char param_count, char* help_text, char *help_text_detailed /* <-may be null*/,	unsigned short validator_count, struct S_ArgValidator *validators); /* help_text_detailed can be null here, since this is a wrapper. if help_text_detailed is null, the struct will have help_text_detailed point at help_text. writeback and finish functions are set to null by default.*/

/* notes: repeated args are undefined but will overwrite. parameters are seperated by space*/
bool Parse_args(struct S_ArgsInfo *args_info, int argc, char *argv[]); /* retuns false if any m_Validator or any m_Finish_parsing calls fail. otherwhise returns true*/
void Print_help_all(struct S_ArgsInfo *args_info); /*argsinfo is a list, so we can print all help text in the list*/
void Print_help(struct S_ArgsInfo *args_info) ;    /* will print detailed help for only one arg */

/* todo: create helper functions like void Arg_add_uint_writeback(struct S_ArgLimit *out_arg_limit,unsigned int *writeback) that allow users to easily set Finish_parsing functions and the data for it. */ 

#endif