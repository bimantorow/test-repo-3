FILE **init_stdout_if_needed()
{
  FILE **result; // rax

  if ( !g_stdout_initialized ) /*0x11eb*/
  {
    if ( &__cxa_finalize ) /*0x11f9*/
      _cxa_finalize(off_4008); /*0x1202*/
    result = get_stdout_ptr(); /*0x1207*/
    g_stdout_initialized = 1; /*0x120c*/
  }
  return result; /*0x1214*/
}