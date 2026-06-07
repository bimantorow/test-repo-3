int allocate_flag_memo()
{
  int v1; // [rsp+4h] [rbp-1Ch]
  FILE *stream; // [rsp+8h] [rbp-18h]

  if ( dword_4090 != -1 ) /*0x1452*/
    return puts("You cant get the flag twice!"); /*0x145b*/
  printf("Allocate to what index? "); /*0x1471*/
  v1 = read_choice(); /*0x1480*/
  if ( (unsigned int)v1 >= 4 ) /*0x1487*/
    return puts("Out of bounds!"); /*0x1496*/
  dword_4090 = v1; /*0x14a3*/
  *((_QWORD *)&unk_40A0 + v1) = malloc(0x20u); /*0x14ce*/
  stream = fopen("flag.txt", "r"); /*0x14e5*/
  fgets(*((char **)&unk_40A0 + dword_4090), 32, stream); /*0x1510*/
  return printf("Ok flag is at index %d\n", dword_4090); /*0x152e*/
}