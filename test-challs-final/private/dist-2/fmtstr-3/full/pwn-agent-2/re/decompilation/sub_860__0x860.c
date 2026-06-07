__int64 (**sub_860())(void)
{
  __int64 (**result)(void); // rax

  if ( !byte_201068 ) /*0x867*/
  {
    if ( &__cxa_finalize ) /*0x875*/
      _cxa_finalize(off_201058); /*0x87e*/
    result = sub_7D0(); /*0x883*/
    byte_201068 = 1; /*0x889*/
  }
  return result; /*0x890*/
}