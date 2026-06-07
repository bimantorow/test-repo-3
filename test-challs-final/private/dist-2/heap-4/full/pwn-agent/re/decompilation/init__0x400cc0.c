void __fastcall init(unsigned int a1, __int64 a2, __int64 a3)
{
  signed __int64 v4; // rbp
  __int64 i; // rbx

  v4 = &off_601D90 - funcs_400D09; /*0x400ce8*/
  init_proc(); /*0x400cec*/
  if ( v4 ) /*0x400cf4*/
  {
    for ( i = 0; i != v4; ++i ) /*0x400cf6*/
      ((void (__fastcall *)(_QWORD, __int64, __int64))funcs_400D09[i])(a1, a2, a3); /*0x400d09*/
  }
}