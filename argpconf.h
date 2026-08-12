
/* where int.h is located (other own library) */
#define ARGCONF_INT_H_PATH "optlibs/int.h"   

/* tries to include "../int.h" */
/* #define ARGCONF_USE_INT_H;              */      


/* if defined helpers like Arg_create_uint_limit will not be generated 
helpers based on uint.h will still be generated if ARGCONF_USE_INT_H is defined*/
/* #define ARGCONF_NO_NORMAL_TYPE_HELPERS  */      

/*if set, will include specifiled file and expects bool, true and false to exist.
 false is expected to be 0.
 if not set, an own bool implementation will be provided by argpass2.h */
/* #define ARGCONF_HAS_BOOL_IMPLEMENTATION */      
                                            
/* where your bool definition is located */
#define ARGCONF_BOOL_DEFINITION_HEADER "defines.h" 

/* if set, will skip all optional checks*/
/*#define ARGCONF_SKIP_NULL_CHECKS */
