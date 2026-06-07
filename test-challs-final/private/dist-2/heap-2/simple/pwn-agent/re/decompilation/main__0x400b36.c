void __fastcall __noreturn main(__int64 a1, char **a2, char **a3)
{
  int v3; // [rsp+Ch] [rbp-4h]

  sub_400716(a1, a2, a3); /*0x400b43*/
  sub_400AE7(); /*0x400b4d*/
  while ( 1 ) /*0x400b5c*/
  {
    v3 = sub_400A17(); /*0x400b5c*/
    if ( v3 == 1 ) /*0x400b63*/
      sub_40073B(); /*0x400b6a*/
    if ( v3 == 2 ) /*0x400b73*/
      sub_40085D(); /*0x400b7a*/
    if ( v3 == 3 ) /*0x400b83*/
      sub_400965(); /*0x400b8a*/
    if ( v3 == 4 ) /*0x400b93*/
      sub_400AA1(); /*0x400b9a*/
    if ( v3 == 5 ) /*0x400ba3*/
      sub_400AB4(); /*0x400baa*/
    if ( v3 == 6 ) /*0x400bb3*/
    {
      puts("Bye."); /*0x400bbc*/
      exit(0); /*0x400bc6*/
    }
  }
}