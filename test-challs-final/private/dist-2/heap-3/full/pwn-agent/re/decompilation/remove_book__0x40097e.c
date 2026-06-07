unsigned __int64 remove_book()
{
  int v1; // [rsp+4h] [rbp-Ch] BYREF
  unsigned __int64 v2; // [rsp+8h] [rbp-8h]

  v2 = __readfsqword(0x28u); /*0x40098f*/
  printf("Where is the book?: ");
  __isoc99_scanf("%d%*c", &v1); /*0x4009b9*/
  free((void *)qword_6020A0[v1]); /*0x4009d9*/
  return __readfsqword(0x28u) ^ v2; /*0x4009f3*/
}