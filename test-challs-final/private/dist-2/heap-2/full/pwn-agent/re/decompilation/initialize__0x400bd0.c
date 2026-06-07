void __fastcall initialize(unsigned int a1, __int64 a2, __int64 a3)
{
  signed __int64 v4; // rbp
  __int64 i; // rbx

  v4 = &off_601E10 - off_601E08; /*0x400bf8*/
  init_proc(); /*0x400bfc*/
  if ( v4 ) /*0x400c04*/
  {
    for ( i = 0; i != v4; ++i ) /*0x400c06*/
      ((void (__fastcall *)(_QWORD, __int64, __int64))off_601E08[i])(a1, a2, a3); /*0x400c19*/
  }
}