__int64 __fastcall main(int a1, char **a2, char **a3)
{
  int index; // [rsp+18h] [rbp-18h] BYREF
  char input_buf[10]; // [rsp+1Eh] [rbp-12h] BYREF
  unsigned __int64 v6; // [rsp+28h] [rbp-8h]

  v6 = __readfsqword(0x28u); /*0x401232*/
  setvbuf(stdout, 0, 2, 0); /*0x401251*/
  strcpy(input_buf, "AAAAAAAAB"); /*0x401260*/
  printf("Free for you: %p\n", &index);
  printf("Where: ");
  if ( (unsigned int)__isoc99_scanf("%d", &index) != 1 ) /*0x4012b7*/
    exit(1); /*0x4012be*/
  while ( index >= 0 )
  {
    printf("Here is your input %d\n", input_buf[index]); /*0x4012e1*/
    printf("Where: ");
    if ( (unsigned int)__isoc99_scanf("%d", &index) != 1 ) /*0x401318*/
      exit(1); /*0x40131f*/
  }
  getchar(); /*0x40132b*/
  printf("Change data: ");
  gets(input_buf); /*0x401350*/
  puts(input_buf); /*0x40135c*/
  return 0; /*0x40137a*/
}