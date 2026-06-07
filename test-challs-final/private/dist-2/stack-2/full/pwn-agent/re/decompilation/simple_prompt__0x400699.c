__int64 __fastcall simple_prompt(int a1, char **a2, char **a3)
{
  _BYTE v4[10]; // [rsp+12h] [rbp-Eh] BYREF
  int v5; // [rsp+1Ch] [rbp-4h]

  setvbuf(stdout, 0, 2, 0); /*0x4006c1*/
  v5 = 5; /*0x4006c6*/
  puts("What do you want?"); /*0x4006d4*/
  gets(v4); /*0x4006e5*/
  puts("Noted."); /*0x4006f1*/
  return 0; /*0x4006fb*/
}