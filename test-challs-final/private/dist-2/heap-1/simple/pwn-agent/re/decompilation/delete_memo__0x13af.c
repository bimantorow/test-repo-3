int delete_memo()
{
  int v1; // [rsp+Ch] [rbp-4h]

  printf("Index: ");
  v1 = read_int(); /*0x13d2*/
  if ( (unsigned int)v1 >= 4 ) /*0x13d9*/
    return puts("Out of bounds!"); /*0x13e8*/
  if ( v1 == dword_4090 ) /*0x13f8*/
    return puts("Lol no"); /*0x1401*/
  free(*((void **)&unk_40A0 + v1)); /*0x1423*/
  return printf("Memo at %d has been deleted\n", v1); /*0x143e*/
}