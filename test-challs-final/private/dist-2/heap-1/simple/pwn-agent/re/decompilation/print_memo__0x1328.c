int print_memo()
{
  int v1; // [rsp+Ch] [rbp-4h]

  printf("Index: ");
  v1 = read_int(); /*0x134b*/
  if ( (unsigned int)v1 >= 4 ) /*0x1352*/
    return puts("Out of bounds!"); /*0x1361*/
  if ( v1 == dword_4090 ) /*0x1371*/
    return puts("Lol no"); /*0x137a*/
  return printf("Data: %s\n", *((const char **)&unk_40A0 + v1));
}