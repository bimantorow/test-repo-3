unsigned __int64 add_book()
{
  int v0; // ebx
  int v2; // [rsp+4h] [rbp-1Ch] BYREF
  unsigned __int64 v3; // [rsp+8h] [rbp-18h]

  v3 = __readfsqword(0x28u); /*0x4007dc*/
  printf("Where do you want to put it?: ");
  __isoc99_scanf("%d%*c", &v2); /*0x400806*/
  v0 = v2; /*0x40080b*/
  qword_6020A0[v0] = malloc(0x18u); /*0x40082d*/
  printf("Title: ");
  __isoc99_scanf("%15[^\n]s", qword_6020A0[v2]); /*0x400869*/
  printf("Page: ");
  __isoc99_scanf("%ld%*c", qword_6020A0[v2] + 16LL); /*0x4008aa*/
  return __readfsqword(0x28u) ^ v3; /*0x4008c4*/
}