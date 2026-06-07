void *lazy_initialize()
{
  void *result; // rax

  if ( !g_lazy_init_done ) /*0x40118b*/
  {
    result = get_lazy_ptr(); /*0x401191*/
    g_lazy_init_done = 1; /*0x401196*/
  }
  return result; /*0x40119e*/
}