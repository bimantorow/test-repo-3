void *ensure_flag_context()
{
  void *result; // rax

  if ( !byte_404048 ) /*0x40118b*/
  {
    result = sub_401110(); /*0x401191*/
    byte_404048 = 1; /*0x401196*/
  }
  return result; /*0x40119e*/
}