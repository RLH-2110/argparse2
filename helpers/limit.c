/* remember this is inserted directly into argpars2.c */

/* limit helpers */


#ifndef ARGCONF_SKIP_NULL_CHECKS  

#define ARG_CREATE_ANY_LIMIT(name, printer, type, arg_type)                   \
/* auto generated  name function*/                                            \
struct S_ArgLimit* name (struct S_ArgLimit *arg_limit, type  const * const limit)\
{\
        if (arg_limit == NULL){                                               \
            fputs(#name " NULL error!\n",stderr);                             \
            global_argpars2_error = 1;                                        \
            return NULL;                                                      \
        }                                                                     \
        arg_limit->m_data = (void*) limit;                                    \
        arg_limit->m_Limit_printer = printer;                                 \
        arg_limit->m_dataSize = sizeof(type);                                 \
        arg_limit->m_dataLength = 1;                                          \
        arg_limit->m_type = arg_type;                                         \
        return arg_limit;                                                     \
}
/* macro end */

#else

#define ARG_CREATE_ANY_LIMIT(name, printer, type, arg_type)                   \
/* auto generated name function*/                                             \
struct S_ArgLimit* name (struct S_ArgLimit *arg_limit, type  const * const limit)\
{\
        arg_limit->m_data = limit;                                            \
        arg_limit->m_Limit_printer = printer;                                 \
        arg_limit->m_dataSize = sizeof(type);                                 \
        arg_limit->m_dataLength = 1;                                          \
        arg_limit->m_type = arg_type;                                         \
        return arg_limit;                                                     \
}
/* macro end */

#endif

#ifndef ARGCONF_NO_NORMAL_TYPE_HELPERS

ARG_CREATE_ANY_LIMIT(
    Arg_create_ulong_limit,
    Limit_printer_numbers_ul,
    unsigned long,
    ARGLIMIT_TYPE_UINT
    )
ARG_CREATE_ANY_LIMIT(
    Arg_create_uint_limit,
    Limit_printer_numbers_ul,
    unsigned int,
    ARGLIMIT_TYPE_UINT
    )
ARG_CREATE_ANY_LIMIT(
    Arg_create_ushort_limit,
    Limit_printer_numbers_ul,
    unsigned short,
    ARGLIMIT_TYPE_UINT
    )
ARG_CREATE_ANY_LIMIT(
    Arg_create_uchar_limit,
    Limit_printer_numbers_ul,
    unsigned char,
    ARGLIMIT_TYPE_UINT
    )

ARG_CREATE_ANY_LIMIT(
    Arg_create_long_limit,
    Limit_printer_numbers_l,
    long,
    ARGLIMIT_TYPE_INT
    )
ARG_CREATE_ANY_LIMIT(
    Arg_create_int_limit,
    Limit_printer_numbers_l,
    int,
    ARGLIMIT_TYPE_INT
    )
ARG_CREATE_ANY_LIMIT(
    Arg_create_short_limit,
    Limit_printer_numbers_l,
    short,
    ARGLIMIT_TYPE_INT
    )
ARG_CREATE_ANY_LIMIT(
    Arg_create_char_limit,
    Limit_printer_numbers_l,
    char,
    ARGLIMIT_TYPE_INT
    )

#endif

#ifdef ARGCONF_USE_INT_H

ARG_CREATE_ANY_LIMIT(
    Arg_create_uint32_limit,
    Limit_printer_numbers_ul,
    uint32,
    ARGLIMIT_TYPE_UINT
    )
ARG_CREATE_ANY_LIMIT(
    Arg_create_uint16_limit,
    Limit_printer_numbers_ul,
    uint16,
    ARGLIMIT_TYPE_UINT
    )
ARG_CREATE_ANY_LIMIT(
    Arg_create_uint8_limit,
    Limit_printer_numbers_ul,
    uint8,
    ARGLIMIT_TYPE_UINT
    )

ARG_CREATE_ANY_LIMIT(
    Arg_create_int32_limit,
    Limit_printer_numbers_l,
    int32,
    ARGLIMIT_TYPE_INT
    )
ARG_CREATE_ANY_LIMIT(
    Arg_create_int16_limit,
    Limit_printer_numbers_l,
    int16,
    ARGLIMIT_TYPE_INT
    )
ARG_CREATE_ANY_LIMIT(
    Arg_create_int8_limit,
    Limit_printer_numbers_l,
    int8,
    ARGLIMIT_TYPE_INT
    )
#endif 
