unsigned __int64 view_book()
{
  int v1; // [rsp+4h] [rbp-Ch] BYREF
  unsigned __int64 v2; // [rsp+8h] [rbp-8h]

  v2 = __readfsqword(0x28u); /*0x4008dc*/
  printf("Where is the book?: ");
  __isoc99_scanf("%d%*c", &v1); /*0x400906*/
  printf("Title: %s\n", (const char *)qword_6020A0[v1]);
  printf("Page: %ld\n", *(_QWORD *)(qword_6020A0[v1] + 16LL));
  return __readfsqword(0x28u) ^ v2; /*0x40097c*/
}