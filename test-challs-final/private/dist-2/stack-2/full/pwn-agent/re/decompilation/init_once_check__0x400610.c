__int64 init_once_check()
{
  __int64 result; // rax

  if ( !byte_601058 ) /*0x400617*/
  {
    result = validate_stdout_offset(); /*0x40061d*/
    byte_601058 = 1; /*0x400623*/
  }
  return result; /*0x40062a*/
}