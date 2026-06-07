unsigned __int64 read_flag_file()
{
  FILE *stream; // [rsp+8h] [rbp-58h]
  char s[72]; // [rsp+10h] [rbp-50h] BYREF
  unsigned __int64 v3; // [rsp+58h] [rbp-8h]

  v3 = __readfsqword(0x28u); /*0x400747*/
  stream = fopen("flag.txt", "r"); /*0x400760*/
  fgets(s, 64, stream); /*0x400774*/
  puts(s); /*0x400780*/
  return __readfsqword(0x28u) ^ v3; /*0x40079a*/
}