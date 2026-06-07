int read_int()
{
  char s[5]; // [rsp+3h] [rbp-Dh] BYREF
  unsigned __int64 v2; // [rsp+8h] [rbp-8h]

  v2 = __readfsqword(0x28u); /*0x11ca*/
  fgets(s, 5, stdin); /*0x11e3*/
  return atoi(s); /*0x1208*/
}