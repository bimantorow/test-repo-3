__int64 lazy_compute_stdout_offset()
{
  __int64 result; // rax

  if ( !byte_601058 ) /*0x400617*/
  {
    result = compute_stdout_offset(); /*0x40061d*/
    byte_601058 = 1; /*0x400623*/
  }
  return result; /*0x40062a*/
}