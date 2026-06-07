void __fastcall init(unsigned int a1, __int64 a2, __int64 a3)
{
  signed __int64 v4; // rbp
  __int64 i; // rbx

  init_proc(); /*0x135c*/
  v4 = &off_3D88 - off_3D80; /*0x1361*/
  if ( v4 ) /*0x1365*/
  {
    for ( i = 0; i != v4; ++i ) /*0x1367*/
      ((void (__fastcall *)(_QWORD, __int64, __int64))off_3D80[i])(a1, a2, a3); /*0x1379*/
  }
}