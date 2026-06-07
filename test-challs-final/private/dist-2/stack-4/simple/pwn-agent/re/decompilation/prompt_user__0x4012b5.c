__int64 prompt_user()
{
  _BYTE v1[80]; // [rsp+0h] [rbp-50h] BYREF

  puts("good luck!"); /*0x4012cb*/
  return gets(v1); /*0x4012e2*/
}