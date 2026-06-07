void *get_placeholder_ptr_lazy()
{
  void *result; // rax

  if ( !byte_404068 ) /*0x40118b*/
  {
    result = return_placeholder_ptr(); /*0x401191*/
    byte_404068 = 1; /*0x401196*/
  }
  return result; /*0x40119e*/
}