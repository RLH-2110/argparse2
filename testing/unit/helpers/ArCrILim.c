 
 /* reminder: this is inserted into the main function via #include */
{
    /* valid data for tests */
    struct S_ArgLimit arg_limit;

    memset(&arg_limit,0,sizeof(arg_limit));

#define ARG_CREATE_ANY_LIMIT_NULLCHECK(funct)   \
    {                                           \
        struct S_ArgLimit *ret;                 \
        INIT_TEST(#funct " null test");         \
        ret = funct (NULL,0);                   \
        TEST(                                   \
                global_argpars2_error != 0 &&   \
                ret == NULL                     \
            );                                  \
        END_TEST;                               \
    }


#ifndef ARGCONF_SKIP_NULL_CHECKS

#ifndef ARGCONF_NO_NORMAL_TYPE_HELPERS

    ARG_CREATE_ANY_LIMIT_NULLCHECK(Arg_create_ulong_limit);
    ARG_CREATE_ANY_LIMIT_NULLCHECK(Arg_create_uint_limit);
    ARG_CREATE_ANY_LIMIT_NULLCHECK(Arg_create_ushort_limit);
    ARG_CREATE_ANY_LIMIT_NULLCHECK(Arg_create_uchar_limit);

    ARG_CREATE_ANY_LIMIT_NULLCHECK(Arg_create_long_limit);
    ARG_CREATE_ANY_LIMIT_NULLCHECK(Arg_create_int_limit);
    ARG_CREATE_ANY_LIMIT_NULLCHECK(Arg_create_short_limit);
    ARG_CREATE_ANY_LIMIT_NULLCHECK(Arg_create_char_limit);

#endif

#ifdef ARGCONF_USE_INT_H

    ARG_CREATE_ANY_LIMIT_NULLCHECK(Arg_create_uint32_limit);
    ARG_CREATE_ANY_LIMIT_NULLCHECK(Arg_create_uint16_limit);
    ARG_CREATE_ANY_LIMIT_NULLCHECK(Arg_create_uint8_limit);

    ARG_CREATE_ANY_LIMIT_NULLCHECK(Arg_create_int32_limit);
    ARG_CREATE_ANY_LIMIT_NULLCHECK(Arg_create_int16_limit);
    ARG_CREATE_ANY_LIMIT_NULLCHECK(Arg_create_int8_limit);

#endif

#endif
    
/*******************************/

#define ARG_CREATE_ANY_LIMIT_CHECK(funct,number,type,arg_type) \
    {                                                   \
        type the_limit;                                 \
        struct S_ArgLimit *ret;                         \
        INIT_TEST(#funct " output test");               \
        the_limit = number;                             \
        ret = funct (&arg_limit,&the_limit);            \
        TEST(                                           \
            global_argpars2_error == 0 &&               \
            arg_limit.m_dataSize == sizeof(type) &&     \
            arg_limit.m_dataLength == 1 &&              \
            arg_limit.m_type == arg_type &&             \
            &arg_limit == ret                           \
        );                                              \
        memset(&arg_limit,0,sizeof(arg_limit));         \
        END_TEST;                                       \
    }


#ifndef ARGCONF_NO_NORMAL_TYPE_HELPERS

    ARG_CREATE_ANY_LIMIT_CHECK
        (Arg_create_ulong_limit,  5,unsigned long,  ARGLIMIT_TYPE_UINT);
    ARG_CREATE_ANY_LIMIT_CHECK
        (Arg_create_uint_limit,   6,unsigned int,   ARGLIMIT_TYPE_UINT);
    ARG_CREATE_ANY_LIMIT_CHECK
        (Arg_create_ushort_limit, 7,unsigned short, ARGLIMIT_TYPE_UINT);
    ARG_CREATE_ANY_LIMIT_CHECK
        (Arg_create_uchar_limit,  8,unsigned char,  ARGLIMIT_TYPE_UINT);

    ARG_CREATE_ANY_LIMIT_CHECK
        (Arg_create_long_limit,   9, long,   ARGLIMIT_TYPE_INT);
    ARG_CREATE_ANY_LIMIT_CHECK
        (Arg_create_int_limit,   10, int,    ARGLIMIT_TYPE_INT);
    ARG_CREATE_ANY_LIMIT_CHECK
        (Arg_create_short_limit, 11, short,   ARGLIMIT_TYPE_INT);
    ARG_CREATE_ANY_LIMIT_CHECK
        (Arg_create_char_limit,  12, char,   ARGLIMIT_TYPE_INT);

#endif

#ifdef ARGCONF_USE_INT_H

    ARG_CREATE_ANY_LIMIT_CHECK
        (Arg_create_uint32_limit, 13,uint32, ARGLIMIT_TYPE_UINT);
    ARG_CREATE_ANY_LIMIT_CHECK
        (Arg_create_uint16_limit, 14,uint16, ARGLIMIT_TYPE_UINT);
    ARG_CREATE_ANY_LIMIT_CHECK
        (Arg_create_uint8_limit,  15,uint8,  ARGLIMIT_TYPE_UINT);

    ARG_CREATE_ANY_LIMIT_CHECK
        (Arg_create_int32_limit,  16,int32,  ARGLIMIT_TYPE_INT);
    ARG_CREATE_ANY_LIMIT_CHECK
        (Arg_create_int16_limit,  17,int16,  ARGLIMIT_TYPE_INT);
    ARG_CREATE_ANY_LIMIT_CHECK
        (Arg_create_int8_limit,   18,int8,   ARGLIMIT_TYPE_INT);

#endif

}

