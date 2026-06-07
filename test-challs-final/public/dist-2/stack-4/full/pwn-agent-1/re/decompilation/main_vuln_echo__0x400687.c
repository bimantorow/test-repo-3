int __fastcall main_vuln_echo(int argc, const char **argv, const char **envp)
{
  _BYTE input_buf[32]; // [rsp+10h] [rbp-20h] BYREF

  setvbuf(_bss_start, 0, 2, 0); /*0x4006af*/
  setvbuf(stdin, 0, 2, 0); /*0x4006cd*/
  setvbuf(stderr, 0, 2, 0); /*0x4006eb*/
  puts("Hello!"); /*0x4006f7*/
  printf("Here I am: %p\n", &printf);
  gets(input_buf); /*0x400723*/
  return 0; /*0x40072d*/
}