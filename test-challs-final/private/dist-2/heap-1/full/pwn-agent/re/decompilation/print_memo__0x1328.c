int print_memo()
{
  int idx; // [rsp+Ch] [rbp-4h]

  printf("Index: ");
  idx = read_choice(); /*0x134b*/
  if ( (unsigned int)idx >= 4 ) /*0x1352*/
    return puts("Out of bounds!"); /*0x1361*/
  if ( idx == g_flag_index ) /*0x1371*/
    return puts("Lol no"); /*0x137a*/
  return printf("Data: %s\n", *((const char **)&g_memo_slots + idx));
}