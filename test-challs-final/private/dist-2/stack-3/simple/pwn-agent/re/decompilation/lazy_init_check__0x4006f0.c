__int64 lazy_init_check()
{
  __int64 result; // rax

  if ( !byte_601068 ) /*0x4006f7*/
  {
    result = check_stdout_address(); /*0x4006fd*/
    byte_601068 = 1; /*0x400703*/
  }
  return result; /*0x40070a*/
}