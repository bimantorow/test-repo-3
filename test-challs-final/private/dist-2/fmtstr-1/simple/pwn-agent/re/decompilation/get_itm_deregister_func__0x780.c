__int64 (**get_itm_deregister_func())(void)
{
  __int64 (**result)(void); // rax

  result = (__int64 (**)(void))((char *)&stdout + 7 - (char *)&stdout); /*0x78f*/
  if ( (unsigned __int64)((char *)&stdout + 7 - (char *)&stdout) > 0xE ) /*0x799*/
  {
    result = &ITM_deregisterTMCloneTable; /*0x79b*/
    if ( &ITM_deregisterTMCloneTable ) /*0x7a5*/
      return (__int64 (**)(void))ITM_deregisterTMCloneTable(); /*0x7a8*/
  }
  return result; /*0x7a7*/
}