int __fastcall prompt_and_get_input(int argc, const char **argv, const char **envp)
{
  _BYTE v4[32]; // [rsp+10h] [rbp-20h] BYREF

  puts("Do you gets it??"); /*0x4005db*/
  gets(v4); /*0x4005ec*/
  return 0; /*0x4005f6*/
}