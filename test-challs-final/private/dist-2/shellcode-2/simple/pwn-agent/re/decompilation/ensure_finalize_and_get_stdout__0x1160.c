FILE **ensure_finalize_and_get_stdout()
{
  FILE **result; // rax

  if ( !byte_4028 ) /*0x116b*/
  {
    if ( &__cxa_finalize ) /*0x1179*/
      _cxa_finalize(off_4008); /*0x1182*/
    result = get_stdout_ptr(); /*0x1187*/
    byte_4028 = 1; /*0x118c*/
  }
  return result; /*0x1194*/
}