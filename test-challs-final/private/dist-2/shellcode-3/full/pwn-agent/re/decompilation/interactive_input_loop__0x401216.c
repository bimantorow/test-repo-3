__int64 __fastcall interactive_input_loop(int a1, char **a2, char **a3)
{
  int idx; // [rsp+18h] [rbp-18h] BYREF
  char buf[10]; // [rsp+1Eh] [rbp-12h] BYREF
  unsigned __int64 stack_canary; // [rsp+28h] [rbp-8h]

  stack_canary = __readfsqword(0x28u); /*0x401232*/
  setvbuf(stdout, 0, 2, 0); /*0x401251*/
  strcpy(buf, "AAAAAAAAB"); /*0x401260*/
  printf("Free for you: %p\n", &idx);
  printf("Where: ");
  if ( (unsigned int)__isoc99_scanf("%d", &idx) != 1 ) /*0x4012b7*/
    exit(1); /*0x4012be*/
  while ( idx >= 0 )
  {
    printf("Here is your input %d\n", buf[idx]); /*0x4012e1*/
    printf("Where: ");
    if ( (unsigned int)__isoc99_scanf("%d", &idx) != 1 ) /*0x401318*/
      exit(1); /*0x40131f*/
  }
  getchar(); /*0x40132b*/
  printf("Change data: ");
  gets(buf); /*0x401350*/
  puts(buf); /*0x40135c*/
  return 0; /*0x40137a*/
}