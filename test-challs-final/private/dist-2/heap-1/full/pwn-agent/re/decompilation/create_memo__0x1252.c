int create_memo()
{
  int idx; // [rsp+Ch] [rbp-4h]

  printf("Index: ");
  idx = read_choice(); /*0x1275*/
  if ( (unsigned int)idx >= 4 ) /*0x127c*/
    return puts("Out of bounds!"); /*0x128b*/
  if ( idx == g_flag_index ) /*0x129e*/
    return puts("Lol no"); /*0x12a7*/
  *((_QWORD *)&g_memo_slots + idx) = malloc(0x20u); /*0x12cf*/
  printf("Enter memo (max 32 characters, no overflow, we use fgets :D): ");
  fgets(*((char **)&g_memo_slots + idx), 32, stdin); /*0x130b*/
  return printf("The new memo is located at index %d\n", idx); /*0x1326*/
}