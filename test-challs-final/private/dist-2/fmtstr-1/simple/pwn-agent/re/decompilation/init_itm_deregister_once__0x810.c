__int64 (**init_itm_deregister_once())(void)
{
  __int64 (**result)(void); // rax

  if ( !byte_201060 ) /*0x817*/
  {
    if ( &__cxa_finalize ) /*0x825*/
      _cxa_finalize(off_201050); /*0x82e*/
    result = get_itm_deregister_func(); /*0x833*/
    byte_201060 = 1; /*0x839*/
  }
  return result; /*0x840*/
}