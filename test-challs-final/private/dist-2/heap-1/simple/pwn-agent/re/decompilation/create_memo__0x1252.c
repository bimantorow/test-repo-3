int create_memo()
{
  int v1; // [rsp+Ch] [rbp-4h]

  printf("Index: ");
  v1 = read_int(); /*0x1275*/
  if ( (unsigned int)v1 >= 4 ) /*0x127c*/
    return puts("Out of bounds!"); /*0x128b*/
  if ( v1 == dword_4090 ) /*0x129e*/
    return puts("Lol no"); /*0x12a7*/
  *((_QWORD *)&unk_40A0 + v1) = malloc(0x20u); /*0x12cf*/
  printf("Enter memo (max 32 characters, no overflow, we use fgets :D): ");
  fgets(*((char **)&unk_40A0 + v1), 32, stdin); /*0x130b*/
  return printf("The new memo is located at index %d\n", v1); /*0x1326*/
}