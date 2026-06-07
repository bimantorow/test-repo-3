FILE **ensure_stdout_initialized()
{
  FILE **result; // rax

  if ( !byte_4088 ) /*0x116b*/
  {
    if ( &_cxa_finalize ) /*0x1179*/
      _cxa_finalize(off_4068); /*0x1182*/
    result = get_stdout_ptr(); /*0x1188*/
    byte_4088 = 1; /*0x118d*/
  }
  return result; /*0x1195*/
}