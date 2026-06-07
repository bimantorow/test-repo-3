int __fastcall vulnerable_main(int argc, const char **argv, const char **envp)
{
  _BYTE v4[32]; // [rsp+10h] [rbp-20h] BYREF

  setvbuf(_bss_start, 0, 2, 0); /*0x4006af*/
  setvbuf(stdin, 0, 2, 0); /*0x4006cd*/
  setvbuf(stderr, 0, 2, 0); /*0x4006eb*/
  puts("Hello!"); /*0x4006f7*/
  printf("Here I am: %p\n", &printf);
  gets(v4);                                     // Unsafe gets: reads up to 31 bytes into stack buffer v4 (32 bytes total), potential overflow. /*0x400723*/
  return 0; /*0x40072d*/
}