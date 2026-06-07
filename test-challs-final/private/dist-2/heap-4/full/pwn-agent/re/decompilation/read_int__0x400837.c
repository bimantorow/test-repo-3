int read_int()
{
  char buf[24]; // [rsp+0h] [rbp-20h] BYREF
  unsigned __int64 v2; // [rsp+18h] [rbp-8h]

  v2 = __readfsqword(0x28u); /*0x400848*/
  read(0, buf, 0x10u); /*0x40085f*/
  return atoi(buf); /*0x400884*/
}