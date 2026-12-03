/* reminder: this is inserted into the main function via #include */
{

/* valid data for tests */
#define TMP_LIMIT 50
    char                str_destination[TMP_LIMIT];
    char                str_destination_checked[TMP_LIMIT];
    char const * const  str_source              = "iPeed\n the";
    char const * const  str_source2             = " new toilet made by Apple";
    size_t              destination_index        = 0;
    size_t              destination_limit       = TMP_LIMIT;

    size_t min_size  = strlen(str_source) + strlen(str_source2) + 1;
#undef TMP_LIMIT

    char const * const expected_result = "iPeed\n the new toilet made by Apple";

    if (min_size > destination_limit){
        fputs
        (
            "!!!!!! unit/internal/Handle_copy_string.c META ERROR!"
            "TMP_LIMIT must be bigger!\n",
            test_log
        );
        puts("META ERROR, check test.log!");
        fclose(test_log); test_log = NULL;
        return EXIT_FAILURE;
    }
    

#ifndef ARGCONF_SKIP_NULL_CHECKS
    {
        INIT_TEST("Handle_copy_string dest null test");
        Handle_copy_string
            (NULL,str_source,&destination_index,destination_limit);
        TEST(global_argpars2_error != 0 && destination_index == 0); 
        destination_index = 0;
        END_TEST;
    }
    {
        INIT_TEST("Handle_copy_string src null test");
        Handle_copy_string
            (str_destination,NULL,&destination_index,destination_limit);
        TEST(global_argpars2_error != 0 && destination_index == 0); 
        destination_index = 0;
        END_TEST;
    }
    {
        INIT_TEST("Handle_copy_string dest index null test");
        Handle_copy_string
            (str_destination,str_source,NULL,destination_limit);
        TEST(global_argpars2_error != 0 && destination_index == 0); 
        destination_index = 0;
        END_TEST;
    }
#endif
    
    {
        size_t invalid_index = destination_limit + 1;
        INIT_TEST("Handle_copy_string dest index OOB");
        Handle_copy_string
            (str_destination,str_source,&invalid_index,destination_limit);
        TEST(global_argpars2_error != 0 && destination_index == 0); 
        destination_index = 0;
        END_TEST;
    }

    {
        INIT_TEST("Handle_copy_string dest limit check A");

        Handle_copy_string
            (str_destination,str_source,&destination_index,min_size - 1);
        Handle_copy_string
            (str_destination,str_source2,&destination_index,min_size - 1);
        TEST(
            global_argpars2_error != 0 && 
            destination_index == strlen(str_source) + 1
        ); 
        destination_index = 0;
        END_TEST;
    }

    {
        INIT_TEST("Handle_copy_string dest limit check B");

        Handle_copy_string
            (str_destination,str_source,&destination_index,strlen(str_source)+1);
        Handle_copy_string
            (str_destination,str_source2,&destination_index,strlen(str_source)+1);
        TEST(
            global_argpars2_error != 0 && 
            destination_index == strlen(str_source) + 1
        ); 
        destination_index = 0;
        END_TEST;
    }

    {
        INIT_TEST("Handle_copy_string dest limit check C");

        Handle_copy_string
            (str_destination,str_source,&destination_index,min_size);
        Handle_copy_string
            (str_destination,str_source2,&destination_index,min_size);
        TEST(global_argpars2_error == 0); 
        destination_index = 0;
        END_TEST;
    }


    {
        INIT_TEST("Handle_copy_string valid data");
        Handle_copy_string(
                str_destination_checked,str_source,
                &destination_index,destination_limit);
        Handle_copy_string(
            str_destination_checked,str_source2,
            &destination_index,destination_limit);
        str_destination_checked[destination_index] = '\0';

        TEST(
            global_argpars2_error == 0 &&
            strcmp(str_destination_checked,expected_result) == 0
        ); 
        destination_index = 0;
        END_TEST;
    }

}
