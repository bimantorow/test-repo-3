__int64 (**get_itm_deregister_func_ptr())(void)
{
  __int64 (**result)(void); // rax

  result = (__int64 (**)(void))((char *)&stdout + 7 - (char *)&stdout); /*0x6ff*/
  if ( (unsigned __int64)((char *)&stdout + 7 - (char *)&stdout) > 0xE ) /*0x709*/
  {
    result = &ITM_deregisterTMCloneTable; /*0x70b*/
    if ( &ITM_deregisterTMCloneTable ) /*0x715*/
      return (__int64 (**)(void))ITM_deregisterTMCloneTable(); /*0x718*/
  }
  return result; /*0x717*/
}