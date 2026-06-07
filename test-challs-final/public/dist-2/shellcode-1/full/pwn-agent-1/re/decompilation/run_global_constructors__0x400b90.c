void __fastcall run_global_constructors(unsigned int a1, __int64 a2, __int64 a3)
{
  signed __int64 v4; // rbp
  __int64 i; // rbx

  v4 = &off_601E08 - funcs_400BD9; /*0x400bb8*/
  init_proc(); /*0x400bbc*/
  if ( v4 ) /*0x400bc4*/
  {
    for ( i = 0; i != v4; ++i ) /*0x400bc6*/
      ((void (__fastcall *)(_QWORD, __int64, __int64))funcs_400BD9[i])(a1, a2, a3); /*0x400bd9*/
  }
}