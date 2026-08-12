!!! This file is unfinished !!!

## S_ArgsInfo

```c
struct S_ArgsInfo{
    /* may only be null if m_validatorCount is zero */
    struct S_ArgValidator **m_validators;

    /* may be null to show the end of the list. */
    struct S_ArgsInfo *m_nextArgsinfo;   

    /* may be null, can be used by m_Finish_parsing to write data anywhere, 
    like writeing back to a bool to save a flag */
    void *m_finish_parsing_writeback;   

    /* may be null. this is executed at the end of parsing,
      every thing was validated, and now the results may need to be saved
      or written back somehow. */
    bool (*m_Finish_parsing)
         (struct S_ArgsInfo *arg_info, unsigned short start,
          unsigned char length, char *argv[]
          ); 
                                         

    char *m_argName;
    char *m_shorthand;        /* may be null, must be shorter than  m_argName*/
    char *m_helpText;
    char *m_helpTextDetailed;    /* may be set to m_helpText, but never null */
    unsigned short m_validatorCount;

    /* size in bytes for m_finish_parsing_writeback*/
    unsigned char m_finish_parsing_writeback_size; 
                                         
    unsigned char m_paramCount;
    bool m_defaultArg;
};
```
todo

## S_ArgValidator

todo

## S_ArgLimit

todo
