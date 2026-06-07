__int64 (**init_cxa_finalize())(void)
{
  __int64 (**result)(void); // rax

  if ( !byte_201050 ) /*0x787*/
  {
    if ( &__cxa_finalize ) /*0x795*/
      _cxa_finalize(off_201040); /*0x79e*/
    result = get_ITM_deregister_ptr(); /*0x7a3*/
    byte_201050 = 1; /*0x7a9*/
  }
  return result; /*0x7b0*/
}