void __fastcall __noreturn main(int a1, char **a2, char **a3)
{
  const char *v3; // rdi
  int v4; // [rsp+1Ch] [rbp-4h]

  setvbuf(stdout, 0, 2, 0); /*0x155d*/
  puts("Pada soal ini, akan diberi program untuk menyimpan sejumlah memo"); /*0x1569*/
  puts("Ada opsi untuk medapatkan memo yang berisi flag, tapi gaboleh dibaca :)"); /*0x1575*/
  v3 = "Gunakan Use-After-Free untuk mendapatkan flagnya"; /*0x157a*/
  puts("Gunakan Use-After-Free untuk mendapatkan flagnya"); /*0x1581*/
  dword_4090 = -1; /*0x1586*/
  while ( 1 ) /*0x15ab*/
  {
    while ( 1 ) /*0x1595*/
    {
      sub_120A(v3); /*0x1595*/
      v4 = sub_11B9(v3); /*0x15a4*/
      if ( v4 != 4 ) /*0x15ab*/
        break; /*0x15ab*/
      sub_1440(v3); /*0x15f6*/
    }
    if ( v4 > 4 ) /*0x15b1*/
    {
LABEL_12:
      v3 = "Invalid choice!"; /*0x15fd*/
      puts("Invalid choice!"); /*0x1604*/
    }
    else
    {
      switch ( v4 ) /*0x15b7*/
      {
        case 3: /*0x15b7*/
          sub_13AF(v3); /*0x15ea*/
          break;
        case 1: /*0x15b7*/
          sub_1252(v3); /*0x15d2*/
          break;
        case 2: /*0x15b7*/
          sub_1328(v3); /*0x15de*/
          break;
        default:
          goto LABEL_12; /*0x15c9*/
      }
    }
  }
}