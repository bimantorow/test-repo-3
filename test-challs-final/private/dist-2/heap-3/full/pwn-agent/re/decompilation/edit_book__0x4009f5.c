unsigned __int64 edit_book()
{
  int v1; // [rsp+4h] [rbp-Ch] BYREF
  unsigned __int64 v2; // [rsp+8h] [rbp-8h]

  v2 = __readfsqword(0x28u); /*0x400a06*/
  printf("Where is the book?: ");
  __isoc99_scanf("%d%*c", &v1); /*0x400a30*/
  printf("Title: ");
  __isoc99_scanf("%15[^\n]s", qword_6020A0[v1]); /*0x400a6d*/
  printf("Page: ");
  __isoc99_scanf("%ld%*c", qword_6020A0[v1] + 16LL); /*0x400aae*/
  return __readfsqword(0x28u) ^ v2; /*0x400ac8*/
}