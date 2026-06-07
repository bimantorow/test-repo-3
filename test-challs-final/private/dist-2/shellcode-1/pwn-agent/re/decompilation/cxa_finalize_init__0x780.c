__int64 (**cxa_finalize_init())(void)
{
  __int64 (**result)(void); // rax

  if ( !g_cxa_finalize_initialized ) /*0x787*/
  {
    if ( &__cxa_finalize ) /*0x795*/
      _cxa_finalize(g_cxa_finalize_ptr); /*0x79e*/
    result = get_itm_deregister_func_ptr(); /*0x7a3*/
    g_cxa_finalize_initialized = 1; /*0x7a9*/
  }
  return result; /*0x7b0*/
}