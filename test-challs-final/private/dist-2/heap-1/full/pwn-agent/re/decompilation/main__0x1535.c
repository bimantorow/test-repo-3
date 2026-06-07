void __fastcall __noreturn main(int a1, char **a2, char **a3)
{
  int choice; // [rsp+1Ch] [rbp-4h]

  setvbuf(stdout, 0, 2, 0); /*0x155d*/
  puts("Pada soal ini, akan diberi program untuk menyimpan sejumlah memo"); /*0x1569*/
  puts("Ada opsi untuk medapatkan memo yang berisi flag, tapi gaboleh dibaca :)"); /*0x1575*/
  puts("Gunakan Use-After-Free untuk mendapatkan flagnya"); /*0x1581*/
  g_flag_index = -1; /*0x1586*/
  while ( 1 ) /*0x15ab*/
  {
    while ( 1 ) /*0x1595*/
    {
      display_menu(); /*0x1595*/
      choice = read_choice(); /*0x15a4*/
      if ( choice != 4 ) /*0x15ab*/
        break; /*0x15ab*/
      allocate_flag_memo(); /*0x15f6*/
    }
    if ( choice > 4 ) /*0x15b1*/
    {
LABEL_13:
      puts("Invalid choice!"); /*0x15fd*/
    }
    else if ( choice == 3 ) /*0x15b7*/
    {
      delete_memo(); /*0x15ea*/
    }
    else
    {
      if ( choice > 3 ) /*0x15bd*/
        goto LABEL_13; /*0x15bd*/
      if ( choice == 1 ) /*0x15c3*/
      {
        create_memo(); /*0x15d2*/
      }
      else
      {
        if ( choice != 2 ) /*0x15c9*/
          goto LABEL_13; /*0x15c9*/
        print_memo(); /*0x15de*/
      }
    }
  }
}