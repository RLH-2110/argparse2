/* how much space is allocated for error strings (stack allocated) */
#define ARGCONF_ERRORSTRING_BUFFER_SIZE 1024 

/* how much space is allocated for limit printers (stack allocated) */
#define ARGCONF_LIMITPRINT_BUFFER_SIZE 128 

/* how many bytes for writing numbers via sprintf 
(signed 32 bit min is 11 chars) (stack allocated) */
#define ARGCONF_SPRINTF_NUMBER_BUFFER 16

/* if we should use int.h (own header for interger sizes) */
/* #define ARGCONF_USE_INT_H                              */   

/* where int.h is located (other own library) */
/* #define ARGCONF_INT_H_PATH "optlibs/int.h" */


/* if defined helpers like Arg_create_uint_limit will not be generated 
helpers based on uint.h will still be generated if ARGCONF_USE_INT_H is defined*/
/* #define ARGCONF_NO_NORMAL_TYPE_HELPERS  */      

/*if set, will include specifiled file and expects bool, true and false to exist.
 false is expected to be 0.
 if not set, an own bool implementation will be provided by argpass2.h */
/* #define ARGCONF_HAS_BOOL_IMPLEMENTATION */      
                                            
/* where your custom bool definition is located. <stdbool.h> should work too */
/* #define ARGCONF_BOOL_DEFINITION_HEADER "defines.h" */

/* if set, will skip all optional null checks*/
/*#define ARGCONF_SKIP_NULL_CHECKS */

/* if set, will skip all optional type checks*/
/*#define ARGCONF_SKIP_TYPE_CHECKS */


