 /* reminder: this is inserted into the main function via #include */
{

/* valid data for tests */
#define TMP_LIMIT 50
    struct S_ArgLimit arg_limit;
    char write_buffer[TMP_LIMIT];
    size_t write_buffer_size = TMP_LIMIT;
#undef TMP_LIMIT


    char const * const long_str   = "-8008";
    char const * const int_str    = "-1337";
    char const * const short_str  = "-69";
    char const * const char_str   = "-7";

    char const * const ulong_str  = "8008";
    char const * const uint_str   = "1337";
    char const * const ushort_str = "69";
    char const * const uchar_str  = "7";

    long           long_value   =                 strtol(long_str,    NULL, 10);
    int            int_value    = (int)           strtol(int_str,     NULL, 10);
    short          short_value  = (short)         strtol(short_str,   NULL, 10);
    char           char_value   = (char)          strtol(char_str,    NULL, 10);

    unsigned long  ulong_value  =                 strtoul(ulong_str,  NULL, 10);
    unsigned int   uint_value   = (unsigned int)  strtoul(uint_str,   NULL, 10);
    unsigned short ushort_value = (unsigned short)strtoul(ushort_str, NULL, 10);
    unsigned char  uchar_value  = (unsigned char) strtoul(uchar_str,  NULL, 10);

    char const * const char_vals_teststr = "-1,-1,-2,-3,-5";
    signed char const char_vals[] = 
    {
        (signed char)-1,(signed char)-1,(signed char)-2,
        (signed char)-3,(signed char)-5
    };

    char const * const uchar_vals_teststr = "1,1,2,3,5";
    unsigned char const uchar_vals[] = 
    {
        (unsigned char)1,(unsigned char)1,(unsigned char)2,
        (unsigned char)3,(unsigned char)5
    };
    

#ifndef ARGCONF_SKIP_NULL_CHECKS
    Arg_create_long_limit(&arg_limit,&long_value);

    {
        INIT_TEST("Limit_printer_numbers_l S_ArgLimit null test");
        Limit_printer_numbers_l(
            NULL,
            write_buffer, 
            write_buffer_size
        );
        TEST(global_argpars2_error != 0); 
        END_TEST;
    }
    {
        INIT_TEST("Limit_printer_numbers_l write_buffer null test");
        Limit_printer_numbers_l(
            &arg_limit,
            NULL, 
            write_buffer_size
        );
        TEST(global_argpars2_error != 0); 
        END_TEST;
    }

    Arg_create_ulong_limit(&arg_limit,&ulong_value);

    {
        INIT_TEST("Limit_printer_numbers_ul S_ArgLimit null test");
        Limit_printer_numbers_ul(
            NULL,
            write_buffer, 
            write_buffer_size
        );
        TEST(global_argpars2_error != 0); 
        END_TEST;
    }
    {
        INIT_TEST("Limit_printer_numbers_ul write_buffer null test");
        Limit_printer_numbers_ul(
            &arg_limit,
            NULL, 
            write_buffer_size
        );
        TEST(global_argpars2_error != 0); 
        END_TEST;
    }
#endif
    

   
/* chat gpt helped with the copy paste stuff from here until the end comment */
    {
        INIT_TEST("Limit_printer_numbers_l S_ArgLimit long test");
        Arg_create_long_limit(&arg_limit,&long_value);
        Limit_printer_numbers_l(
            &arg_limit,
            write_buffer, 
            write_buffer_size
        );
        TEST(
            global_argpars2_error == 0 &&
            strcmp(write_buffer,long_str) == 0
        ); 
        END_TEST;
    }

    {
        INIT_TEST("Limit_printer_numbers_l int test");
        Arg_create_int_limit(&arg_limit, &int_value);
        Limit_printer_numbers_l(
            &arg_limit,
            write_buffer, 
            write_buffer_size
        );
        TEST(
            global_argpars2_error == 0 &&
            strcmp(write_buffer, int_str) == 0
        ); 
        END_TEST;
    }

    {
        INIT_TEST("Limit_printer_numbers_l short test");
        Arg_create_short_limit(&arg_limit, &short_value);
        Limit_printer_numbers_l(
            &arg_limit,
            write_buffer, 
            write_buffer_size
        );
        TEST(
            global_argpars2_error == 0 &&
            strcmp(write_buffer, short_str) == 0
        ); 
        END_TEST;
    }

    {
        INIT_TEST("Limit_printer_numbers_l char test");
        Arg_create_char_limit(&arg_limit, &char_value);
        Limit_printer_numbers_l(
            &arg_limit,
            write_buffer, 
            write_buffer_size
        );
        TEST(
            global_argpars2_error == 0 &&
            strcmp(write_buffer, char_str) == 0
        ); 
        END_TEST;
    }


    /* --- UNSIGNED TYPES TESTS (Limit_printer_numbers_ul) --- */

    {
        INIT_TEST("Limit_printer_numbers_ul ulong test");
        Arg_create_ulong_limit(&arg_limit, &ulong_value);
        Limit_printer_numbers_ul(
            &arg_limit,
            write_buffer, 
            write_buffer_size
        );
        TEST(
            global_argpars2_error == 0 &&
            strcmp(write_buffer, ulong_str) == 0
        ); 
        END_TEST;
    }

    {
        INIT_TEST("Limit_printer_numbers_ul uint test");
        Arg_create_uint_limit(&arg_limit, &uint_value);
        Limit_printer_numbers_ul(
            &arg_limit,
            write_buffer, 
            write_buffer_size
        );
        TEST(
            global_argpars2_error == 0 &&
            strcmp(write_buffer, uint_str) == 0
        ); 
        END_TEST;
    }

    {
        INIT_TEST("Limit_printer_numbers_ul ushort test");
        Arg_create_ushort_limit(&arg_limit, &ushort_value);
        Limit_printer_numbers_ul(
            &arg_limit,
            write_buffer, 
            write_buffer_size
        );
        TEST(
            global_argpars2_error == 0 &&
            strcmp(write_buffer, ushort_str) == 0
        ); 
        END_TEST;
    }

    {
        INIT_TEST("Limit_printer_numbers_ul uchar test");
        Arg_create_uchar_limit(&arg_limit, &uchar_value);
        Limit_printer_numbers_ul(
            &arg_limit,
            write_buffer, 
            write_buffer_size
        );
        TEST(
            global_argpars2_error == 0 &&
            strcmp(write_buffer, uchar_str) == 0
        ); 
        END_TEST;
    }
/* chat gpt stuff ends here */

#ifndef ARGCONF_SKIP_TYPE_CHECKS
     {
        INIT_TEST("Limit_printer_numbers_l type mishmatch test");
        Arg_create_uchar_limit(&arg_limit, &uchar_value);
        Limit_printer_numbers_l(
            &arg_limit,
            write_buffer, 
            write_buffer_size
        );
        TEST(global_argpars2_error != 0); 
        END_TEST;
    }
    {
        INIT_TEST("Limit_printer_numbers_ul type mishmatch test");
        Arg_create_char_limit(&arg_limit, &char_value);
        Limit_printer_numbers_ul(
            &arg_limit,
            write_buffer, 
            write_buffer_size
        );
        TEST(global_argpars2_error != 0); 
        END_TEST;
    }
#endif

    {
        INIT_TEST("Limit_printer_numbers_l unsuported size test");
        Arg_create_char_limit(&arg_limit, &char_value);
        arg_limit.m_dataSize = 13;
        Limit_printer_numbers_l(
            &arg_limit,
            write_buffer, 
            write_buffer_size
        );
        TEST(global_argpars2_error != 0); 
        END_TEST;
    }
    {
        INIT_TEST("Limit_printer_numbers_ul unsuported size test");
        Arg_create_uchar_limit(&arg_limit, &uchar_value);
        arg_limit.m_dataSize = 13;
        Limit_printer_numbers_ul(
            &arg_limit,
            write_buffer, 
            write_buffer_size
        );
        TEST(global_argpars2_error != 0); 
        END_TEST;
    }


    {
        INIT_TEST("Limit_printer_numbers_l small buffer test");
        Arg_create_char_limit(&arg_limit, &char_value);
        Limit_printer_numbers_l(
            &arg_limit,
            write_buffer, 
            1
        );
        TEST(global_argpars2_error != 0); 
        END_TEST;
    }
    {
        INIT_TEST("Limit_printer_numbers_ul small buffer test");
        Arg_create_uchar_limit(&arg_limit, &uchar_value);
        Limit_printer_numbers_ul(
            &arg_limit,
            write_buffer, 
            1
        );
        TEST(global_argpars2_error != 0); 
        END_TEST;
    }

    {
        INIT_TEST("Limit_printer_numbers_l array test");

        arg_limit.m_data = char_vals;
        arg_limit.m_dataSize = sizeof(signed char);
        arg_limit.m_dataLength = sizeof(char_vals) / sizeof(signed char);
        arg_limit.m_type = ARGLIMIT_TYPE_INT;

        Limit_printer_numbers_l(
            &arg_limit,
            write_buffer, 
            write_buffer_size
        );
        TEST(
            global_argpars2_error == 0 &&
            strcmp(write_buffer, char_vals_teststr) == 0
        ); 
        END_TEST;
    }

    {
        INIT_TEST("Limit_printer_numbers_ul array test");

        arg_limit.m_data = uchar_vals;
        arg_limit.m_dataSize = sizeof(unsigned char);
        arg_limit.m_dataLength = sizeof(uchar_vals) / sizeof(unsigned char);
        arg_limit.m_type = ARGLIMIT_TYPE_UINT;

        Limit_printer_numbers_ul(
            &arg_limit,
            write_buffer, 
            write_buffer_size
        );
        TEST(
            global_argpars2_error == 0 &&
            strcmp(write_buffer, uchar_vals_teststr) == 0
        ); 
        END_TEST;
    }
}

