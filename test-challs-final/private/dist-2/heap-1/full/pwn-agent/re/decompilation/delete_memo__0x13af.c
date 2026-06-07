int delete_memo()
{
  int idx; // [rsp+Ch] [rbp-4h]

  printf("Index: ");
  idx = read_choice(); /*0x13d2*/
  if ( (unsigned int)idx >= 4 ) /*0x13d9*/
    return puts("Out of bounds!"); /*0x13e8*/
  if ( idx == g_flag_index ) /*0x13f8*/
    return puts("Lol no"); /*0x1401*/
  free(*((void **)&g_memo_slots + idx)); /*0x1423*/
  return printf("Memo at %d has been deleted\n", idx); /*0x143e*/
}