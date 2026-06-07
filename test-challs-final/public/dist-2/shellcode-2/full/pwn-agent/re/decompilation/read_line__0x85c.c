char *__fastcall read_line(char *a1, size_t a2)
{
  size_t n; // [rsp+10h] [rbp-10h] BYREF
  char *lineptr; // [rsp+18h] [rbp-8h] BYREF

  lineptr = 0; /*0x86c*/
  getline(&lineptr, &n, stdin); /*0x889*/
  return strncpy(a1, lineptr, a2); /*0x8a6*/
}