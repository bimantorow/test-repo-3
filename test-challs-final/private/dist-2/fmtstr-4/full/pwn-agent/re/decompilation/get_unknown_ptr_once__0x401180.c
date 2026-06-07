void *get_unknown_ptr_once()
{
  void *result; // rax

  if ( !byte_404068 ) /*0x40118b*/
  {
    result = return_unknown_address(); /*0x401191*/
    byte_404068 = 1; /*0x401196*/
  }
  return result; /*0x40119e*/
}