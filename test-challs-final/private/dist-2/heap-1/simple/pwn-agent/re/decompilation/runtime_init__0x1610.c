void __fastcall runtime_init(unsigned int a1, __int64 a2, __int64 a3)
{
  signed __int64 v4; // rbp
  __int64 i; // rbx

  init_proc(); /*0x163c*/
  v4 = &off_3DF0 - off_3DE8; /*0x1641*/
  if ( v4 ) /*0x1645*/
  {
    for ( i = 0; i != v4; ++i ) /*0x1647*/
      ((void (__fastcall *)(_QWORD, __int64, __int64))off_3DE8[i])(a1, a2, a3); /*0x1659*/
  }
}