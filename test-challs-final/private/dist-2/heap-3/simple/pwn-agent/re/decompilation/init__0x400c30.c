void __fastcall init(unsigned int a1, __int64 a2, __int64 a3)
{
  signed __int64 v4; // rbp
  __int64 i; // rbx

  v4 = &off_601E18 - funcs_400C79; /*0x400c58*/
  init_proc(); /*0x400c5c*/
  if ( v4 ) /*0x400c64*/
  {
    for ( i = 0; i != v4; ++i ) /*0x400c66*/
      ((void (__fastcall *)(_QWORD, __int64, __int64))funcs_400C79[i])(a1, a2, a3); /*0x400c79*/
  }
}