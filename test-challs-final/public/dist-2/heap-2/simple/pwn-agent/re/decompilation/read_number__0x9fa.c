__int64 read_number()
{
  char s[40]; // [rsp+0h] [rbp-30h] BYREF
  unsigned __int64 v2; // [rsp+28h] [rbp-8h]

  v2 = __readfsqword(0x28u); /*0xa0b*/
  fgets(s, 32, stdin); /*0xa24*/
  return atol(s); /*0xa49*/
}