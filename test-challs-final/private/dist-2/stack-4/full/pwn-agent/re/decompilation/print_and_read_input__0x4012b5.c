__int64 print_and_read_input()
{
  _BYTE input_buffer[80]; // [rsp+0h] [rbp-50h] BYREF

  puts("good luck!"); /*0x4012cb*/
  return gets(input_buffer); /*0x4012e2*/
}