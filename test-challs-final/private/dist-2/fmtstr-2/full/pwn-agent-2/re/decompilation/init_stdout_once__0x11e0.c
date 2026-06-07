__int64 init_stdout_once()
{
  __int64 result; // rax

  if ( !byte_4018 ) /*0x11eb*/
  {
    if ( &__cxa_finalize ) /*0x11f9*/
      _cxa_finalize(off_4008); /*0x1202*/
    result = sub_1170(); /*0x1207*/
    byte_4018 = 1; /*0x120c*/
  }
  return result; /*0x1214*/
}