__int64 init_once_check()
{
  __int64 result; // rax

  if ( !byte_601048 ) /*0x4005b7*/
  {
    result = check_stdout_offset(); /*0x4005bd*/
    byte_601048 = 1; /*0x4005c3*/
  }
  return result; /*0x4005ca*/
}