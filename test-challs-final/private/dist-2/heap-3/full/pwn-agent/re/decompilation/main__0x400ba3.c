void __fastcall __noreturn main(__int64 a1, char **a2, char **a3)
{
  int v3; // [rsp+1Ch] [rbp-4h]

  sub_400ACA(a1, a2, a3); /*0x400bb7*/
  sub_400AEF(); /*0x400bc1*/
  while ( 1 ) /*0x400bd0*/
  {
    v3 = sub_400B02(); /*0x400bd0*/
    if ( v3 == 1 ) /*0x400bd7*/
      sub_4007CA(); /*0x400bde*/
    if ( v3 == 2 ) /*0x400be7*/
      sub_4008CB(); /*0x400bee*/
    if ( v3 == 3 ) /*0x400bf7*/
      sub_40097E(); /*0x400bfe*/
    if ( v3 == 4 ) /*0x400c07*/
      sub_4009F5(); /*0x400c0e*/
    if ( v3 == 5 ) /*0x400c17*/
    {
      puts("Bye."); /*0x400c20*/
      exit(0); /*0x400c2a*/
    }
  }
}