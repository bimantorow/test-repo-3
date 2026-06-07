int __fastcall main(int argc, const char **argv, const char **envp)
{
  _QWORD input_buf[2]; // [rsp+10h] [rbp-30h] BYREF
  unsigned __int64 magic_const; // [rsp+20h] [rbp-20h]
  int unused_flag; // [rsp+28h] [rbp-18h]
  unsigned __int64 stack_canary; // [rsp+38h] [rbp-8h]

  stack_canary = __readfsqword(0x28u); /*0x400659*/
  input_buf[0] = 0; /*0x40065f*/
  input_buf[1] = 0; /*0x400667*/
  magic_const = 0xDEADBEEF00000000LL; /*0x40066f*/
  unused_flag = 0; /*0x400677*/
  puts("Are you a big boiiiii??"); /*0x40068a*/
  read(0, input_buf, 0x18u); /*0x4006a0*/
  if ( HIDWORD(magic_const) == -889996562 )     // Check magic constant; if matches spawn a shell, otherwise show date /*0x4006ad*/
    invoke_system("/bin/bash"); /*0x4006b4*/
  else
    invoke_system("/bin/date"); /*0x4006c0*/
  return 0; /*0x4006de*/
}