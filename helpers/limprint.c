/* remember this is inserted directly into argpars2.c */



/* ## m_Limit_printer implementations ## */

/* for numbers of type long or smaller */
char * Limit_printer_numbers_l(
        struct S_ArgLimit const * const this,
        char *write_buffer, 
        size_t const write_buffer_size
    )
{

    size_t destination_index = 0; /* for write_buffer */
    unsigned short data_index;   /* for m_dataLength */
    char tmp_num_buffer[ARGCONF_LIMITPRINT_BUFFER_SIZE];

#ifndef ARGCONF_SKIP_NULL_CHECKS
    if (this == NULL || write_buffer == NULL){
        fputs("Error: NULL error in Limit_printer_numbers_l!\n",stderr);
        global_argpars2_error = 1;
        return NULL;
    }
#endif

#ifndef ARGCONF_SKIP_TYPE_CHECKS
    if (this->m_type != ARGLIMIT_TYPE_INT){
        fputs("Error: Type mishmatch in Limit_printer_numbers_l!\n",stderr);
        global_argpars2_error = 1;
        return NULL;
    }
#endif

    for (data_index = 0;data_index < this->m_dataLength;data_index++){

        if (this->m_dataSize      == sizeof(signed long)) {
            sprintf(
                    tmp_num_buffer,
                    "%li",
                    ((signed long const *)(this->m_data))[data_index]
            );
        }
        else if (this->m_dataSize == sizeof(signed int)) {
            sprintf(
                    tmp_num_buffer,
                    "%i",
                    ((signed int const *)(this->m_data))[data_index]
                );
        }
        else if (this->m_dataSize == sizeof(signed short)) {
            sprintf(
                    tmp_num_buffer,
                    "%hi",
                    ((signed short const *)(this->m_data))[data_index]
                );
        }
        else if (this->m_dataSize == sizeof(signed char)) {
            sprintf(
                    tmp_num_buffer,
                    "%i",
                    (signed int)(((char const *)(this->m_data))[data_index])
                );
        }
        else {
            global_argpars2_error = 1;
            fprintf(
                stderr,
                "Limit_printer_numbers_ul error: unsupported data size: %hu\n",
                this->m_dataSize
            );
            return NULL;
        }
        Handle_copy_string
            (write_buffer,tmp_num_buffer,&destination_index,write_buffer_size);
        if (global_argpars2_error != 0){
            fputs("Limit_printer_numbers_l: global_argpars2_error fallthough "
                  "from Handle_copy_string! clear global_argpars2_error "
                  "before function call if that's incorrect.\n",stderr);
            return NULL;
        }
        if (destination_index < write_buffer_size){
            if (data_index + 1 >= this->m_dataLength)
                write_buffer[destination_index++] = '\0';
            else
                write_buffer[destination_index++] = ',';
        }else{
            fputs("Limit_printer_numbers_l: write buffer too small!\n",stderr);
            return NULL;
        }

    }

    return write_buffer;
} 






/* for numbers of type unsigned long or smaller */
char * Limit_printer_numbers_ul(
        struct S_ArgLimit const * const this,
        char *write_buffer, 
        size_t const write_buffer_size
    )
{

    size_t destination_index = 0; /* for write_buffer */
    unsigned short data_index;   /* for m_dataLength */
    char tmp_num_buffer[ARGCONF_LIMITPRINT_BUFFER_SIZE];

#ifndef ARGCONF_SKIP_NULL_CHECKS
    if (this == NULL || write_buffer == NULL){
        fputs("Error: NULL error in Limit_printer_numbers_ul!\n",stderr);
        global_argpars2_error = 1;
        return NULL;
    }
#endif

#ifndef ARGCONF_SKIP_TYPE_CHECKS
    if (this->m_type != ARGLIMIT_TYPE_UINT){
        fputs("Error: Type mishmatch in Limit_printer_numbers_ul!\n",stderr);
        global_argpars2_error = 1;
        return NULL;
    }
#endif

    for (data_index = 0;data_index < this->m_dataLength;data_index++){

        if (this->m_dataSize      == sizeof(unsigned long)) {
            sprintf(
                    tmp_num_buffer,
                    "%lu",
                    ((unsigned long const *)(this->m_data))[data_index]
            );
        }
        else if (this->m_dataSize == sizeof(unsigned int)) {
            sprintf(
                    tmp_num_buffer,
                    "%u",
                    ((unsigned int const *)(this->m_data))[data_index]
                );
        }
        else if (this->m_dataSize == sizeof(unsigned short)) {
            sprintf(
                    tmp_num_buffer,
                    "%hu",
                    ((unsigned short const *)(this->m_data))[data_index]
                );
        }
        else if (this->m_dataSize == sizeof(unsigned char)) {
            sprintf(
                    tmp_num_buffer,
                    "%u",
                    (unsigned int)(((char const *)(this->m_data))[data_index])
                );
        }
        else {
            global_argpars2_error = 1;
            fprintf(
                stderr,
                "Limit_printer_numbers_ul error: unsupported data size: %hu\n",
                this->m_dataSize
            );
            return NULL;
        }

        Handle_copy_string
            (write_buffer,tmp_num_buffer,&destination_index,write_buffer_size);
        if (global_argpars2_error != 0){
            fputs("Limit_printer_numbers_ul: global_argpars2_error fallthough "
                  "from Handle_copy_string! clear global_argpars2_error "
                  "before function call if that's incorrect.\n",stderr);
            return NULL;
        }
        if (destination_index < write_buffer_size){
            if (data_index + 1 >= this->m_dataLength)
                write_buffer[destination_index++] = '\0';
            else
                write_buffer[destination_index++] = ',';
        }else{
            fputs("Limit_printer_numbers_ul: write buffer too small!\n",stderr);
            return NULL;
        }

    }

    return write_buffer;
} 
