// Main: reads input, prints it directly (format string vulnerability) and shows address of system as a gift.
__int64 __fastcall main(__int64 a1, char **a2, char **a3)
{
  char s[72]; // [rsp+0h] [rbp-50h] BYREF
  unsigned __int64 v5; // [rsp+48h] [rbp-8h]

  v5 = __readfsqword(0x28u); /*0x401230*/
  init_stdio_unbuffered(a1, a2, a3); /*0x401236*/
  printf("Gift for you: %p\n", &system);
  do /*0x401298*/
  {
    fgets(s, 64, stdin); /*0x40126c*/
    printf(s); /*0x40127d*/
  }
  while ( strncmp(s, "quit", 4u) ); /*0x401298*/
  return 0; /*0x4012ba*/
}