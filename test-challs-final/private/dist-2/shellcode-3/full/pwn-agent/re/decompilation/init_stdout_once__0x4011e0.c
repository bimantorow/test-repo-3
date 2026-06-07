FILE **init_stdout_once()
{
  FILE **result; // rax

  if ( !byte_404070 ) /*0x4011eb*/
  {
    result = get_stdout_ptr(); /*0x4011f1*/
    byte_404070 = 1; /*0x4011f6*/
  }
  return result; /*0x4011fe*/
}