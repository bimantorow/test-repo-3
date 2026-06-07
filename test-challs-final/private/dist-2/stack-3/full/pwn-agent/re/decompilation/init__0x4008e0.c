void __fastcall init(unsigned int a1, __int64 a2, __int64 a3)
{
  signed __int64 v4; // rbp
  __int64 i; // rbx

  v4 = &off_600E10 - off_600E08; /*0x400908*/
  init_proc(); /*0x40090c*/
  if ( v4 ) /*0x400914*/
  {
    for ( i = 0; i != v4; ++i ) /*0x400916*/
      ((void (__fastcall *)(_QWORD, __int64, __int64))off_600E08[i])(a1, a2, a3); /*0x400929*/
  }
}