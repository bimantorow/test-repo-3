int print_flag_file()
{
  char s[72]; // [rsp+0h] [rbp-50h] BYREF
  FILE *stream; // [rsp+48h] [rbp-8h]

  stream = fopen("flag.txt", "r"); /*0x400671*/
  fgets(s, 64, stream); /*0x400685*/
  return puts(s); /*0x400697*/
}