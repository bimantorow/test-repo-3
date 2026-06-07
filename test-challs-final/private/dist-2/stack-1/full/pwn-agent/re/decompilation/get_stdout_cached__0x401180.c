FILE **get_stdout_cached()
{
  FILE **result; // rax

  if ( !byte_404058 ) /*0x40118b*/
  {
    result = get_stdout_address(); /*0x401191*/
    byte_404058 = 1; /*0x401196*/
  }
  return result; /*0x40119e*/
}