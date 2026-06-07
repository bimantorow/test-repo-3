__int64 (**sub_810())(void)
{
  __int64 (**result)(void); // rax

  if ( !byte_201060 ) /*0x817*/
  {
    if ( &__cxa_finalize ) /*0x825*/
      _cxa_finalize(off_201050); /*0x82e*/
    result = init_itm_deregister(); /*0x833*/
    byte_201060 = 1; /*0x839*/
  }
  return result; /*0x840*/
}