void __fastcall __noreturn menu_loop(__int64 a1, char **a2, char **a3)
{
  int v3; // [rsp+Ch] [rbp-4h]

  configure_stdout_buffer(a1, a2, a3); /*0x400b43*/
  print_welcome_message(); /*0x400b4d*/
  while ( 1 ) /*0x400b5c*/
  {
    v3 = get_menu_choice(); /*0x400b5c*/
    if ( v3 == 1 ) /*0x400b63*/
      add_item(); /*0x400b6a*/
    if ( v3 == 2 ) /*0x400b73*/
      edit_item(); /*0x400b7a*/
    if ( v3 == 3 ) /*0x400b83*/
      list_items(); /*0x400b8a*/
    if ( v3 == 4 ) /*0x400b93*/
      sell_not_allowed_msg(); /*0x400b9a*/
    if ( v3 == 5 ) /*0x400ba3*/
      reveal_flag(); /*0x400baa*/
    if ( v3 == 6 ) /*0x400bb3*/
    {
      puts("Bye."); /*0x400bbc*/
      exit(0); /*0x400bc6*/
    }
  }
}