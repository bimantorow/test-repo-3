__int64 show_menu_and_get_choice()
{
  unsigned int v1; // [rsp+Ch] [rbp-4h] BYREF

  puts("Menu:"); /*0x400a26*/
  puts("1. Add item"); /*0x400a32*/
  puts("2. Edit item"); /*0x400a3e*/
  puts("3. List of added items"); /*0x400a4a*/
  puts("4. Sell item"); /*0x400a56*/
  puts("5. Get flag"); /*0x400a62*/
  puts("6. Exit"); /*0x400a6e*/
  printf("> "); /*0x400a7f*/
  __isoc99_scanf("%d", &v1); /*0x400a97*/
  return v1; /*0x400a9f*/
}