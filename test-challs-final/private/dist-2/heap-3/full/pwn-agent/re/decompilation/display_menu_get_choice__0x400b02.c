__int64 display_menu_get_choice()
{
  unsigned int v1; // [rsp+4h] [rbp-Ch] BYREF
  unsigned __int64 v2; // [rsp+8h] [rbp-8h]

  v2 = __readfsqword(0x28u); /*0x400b13*/
  puts("\nMenu:"); /*0x400b20*/
  puts("1. Add a book to shelf"); /*0x400b2c*/
  puts("2. Read a book from shelf"); /*0x400b38*/
  puts("3. Remove book from shelf"); /*0x400b44*/
  puts("4. Edit book"); /*0x400b50*/
  puts("5. Exit"); /*0x400b5c*/
  printf("> "); /*0x400b6d*/
  __isoc99_scanf("%d%*c", &v1); /*0x400b85*/
  return v1; /*0x400ba1*/
}