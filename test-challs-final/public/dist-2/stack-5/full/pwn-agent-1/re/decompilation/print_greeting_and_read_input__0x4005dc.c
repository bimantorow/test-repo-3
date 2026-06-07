int __fastcall print_greeting_and_read_input(int argc, const char **argv, const char **envp)
{
  _BYTE input_buf[32]; // [rsp+0h] [rbp-20h] BYREF

  init_stdio(); /*0x4005e9*/
  puts("Hello"); /*0x4005f5*/
  gets(input_buf); /*0x400606*/
  return 0; /*0x400610*/
}