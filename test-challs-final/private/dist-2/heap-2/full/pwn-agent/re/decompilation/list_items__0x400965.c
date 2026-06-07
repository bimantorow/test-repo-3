int list_items()
{
  int i; // [rsp+Ch] [rbp-4h]

  puts("\n==========================================="); /*0x400974*/
  puts("Item List"); /*0x400980*/
  for ( i = 0; i < g_item_count; ++i )
  {
    printf("Name: %s\n", *(const char **)(g_items[i] + 8LL));
    printf("Price: %ld\n", *(_QWORD *)g_items[i]);
    puts(byte_400D55); /*0x4009f4*/
  }
  return puts("===========================================\n"); /*0x400a15*/
}