int __fastcall prompt_and_read(int argc, const char **argv, const char **envp)
{
  _BYTE input_buf[32]; // [rsp+10h] [rbp-20h] BYREF

  puts("Do you gets it??"); /*0x4005db*/
  gets(input_buf); /*0x4005ec*/
  return 0; /*0x4005f6*/
}