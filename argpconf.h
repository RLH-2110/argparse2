
#define ARGCONF_INT_H_PATH "int.h"                 /* where int.h is located (other own library) */
/* #define ARGCONF_USE_INT_H;              */      /* tries to include "../int.h" */

/* #define ARGCONF_NO_NORMAL_TYPE_HELPERS  */      /* if defined helpers like Arg_create_uint_limit will not be generated ( helpers relying on uint.h will still be generated if ARGCONF_USE_INT_H is defined )*/

/* #define ARGCONF_HAS_BOOL_IMPLEMENTATION */      /* if set, will include specifiled file and expects bool, true and false to exist. false is expected to be 0. 
                                                   /* if not, an own bool implementation will be provided by argpass2.h */
#define ARGCONF_BOOL_DEFINITION_HEADER "defines.h" /* where your bool definition is located */
