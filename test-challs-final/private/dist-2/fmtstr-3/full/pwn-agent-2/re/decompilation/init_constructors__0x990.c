void __fastcall init_constructors(unsigned int a1, __int64 a2, __int64 a3)
{
  signed __int64 v4; // rbp
  __int64 i; // rbx

  v4 = &off_200DE0 - off_200DD8; /*0x9b8*/
  init_proc(); /*0x9bc*/
  if ( v4 ) /*0x9c4*/
  {
    for ( i = 0; i != v4; ++i ) /*0x9c6*/
      ((void (__fastcall *)(_QWORD, __int64, __int64))off_200DD8[i])(a1, a2, a3); /*0x9d9*/
  }
}