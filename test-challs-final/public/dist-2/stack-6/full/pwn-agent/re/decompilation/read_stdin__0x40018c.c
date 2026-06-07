__int64 read_stdin()
{
  signed __int64 v0; // rax
  char buf[32]; // [rsp+0h] [rbp-20h] BYREF

  v0 = sys_read(0, buf, 0x200u); /*0x4001a4*/
  return 0; /*0x4001ab*/
}