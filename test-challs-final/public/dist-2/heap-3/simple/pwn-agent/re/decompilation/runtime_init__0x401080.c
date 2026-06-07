void __fastcall runtime_init(unsigned int a1, __int64 a2, __int64 a3)
{
  __int64 v4; // rbx
  signed __int64 v5; // rbp

  v4 = 0; /*0x4010a4*/
  v5 = &off_601E18 - off_601E10; /*0x4010a6*/
  init_proc(); /*0x4010ae*/
  if ( v5 ) /*0x4010b6*/
  {
    do /*0x4010d4*/
      ((void (__fastcall *)(_QWORD, __int64, __int64))off_601E10[v4++])(a1, a2, a3); /*0x4010c9*/
    while ( v4 != v5 ); /*0x4010d4*/
  }
}