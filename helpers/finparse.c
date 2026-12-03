/* remember this is inserted directly into argpars2.c */

/* ## m_Finish_parsing implementations ##*/

bool Finish_parsing_number_writeback_long (struct S_ArgsInfo *arg_info,
 unsigned short start, unsigned char length, char *argv[]){

    #ifndef ARGCONF_SKIP_TYPE_CHECKS
    if (arg_info->m_finish_parsing_writeback_size != sizeof(long)){
        fputs("Finish_parsing_number_writeback_long type mishmatch error!\n",stderr);
        global_argpars2_error = 1;
        return false;
    }
    #endif

    #ifndef ARGCONF_SKIP_NULL_CHECKS
        if (arg_info->m_finish_parsing_writeback == 0){
            fputs("Finish_parsing_number_writeback_long NULL error!\n",stderr);
            global_argpars2_error = 1;
            return false;
        }
    #endif

    if (length != 0)
        *((long*)(arg_info->m_finish_parsing_writeback)) 
                                                    = strtol(argv[start+1],0,0);

    return true;
}
