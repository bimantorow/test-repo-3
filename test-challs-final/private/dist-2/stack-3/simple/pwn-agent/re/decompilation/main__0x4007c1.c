__int64 __fastcall main(__int64 a1, char **a2, char **a3)
{
  int i; // [rsp+2Ch] [rbp-44h]
  double v5[5]; // [rsp+30h] [rbp-40h] BYREF
  _BYTE v6[10]; // [rsp+5Eh] [rbp-12h] BYREF
  unsigned __int64 v7; // [rsp+68h] [rbp-8h]

  v7 = __readfsqword(0x28u); /*0x4007d9*/
  sub_40079C(a1, a2, a3); /*0x4007e4*/
  puts("How many times?"); /*0x4007f0*/
  __isoc99_scanf("%d", &dword_601078); /*0x400808*/
  for ( i = 0; i < dword_601078; ++i ) /*0x40080d*/
  {
    __isoc99_scanf("%lf", &v5[i]); /*0x400836*/
    *(double *)&qword_601070 = *(double *)&qword_601070 + v5[i]; /*0x400852*/
  }
  printf("Result: %a\n\n", *(double *)&qword_601070);
  puts("Say something:"); /*0x400891*/
  __isoc99_scanf("%s", v6); /*0x4008a9*/
  puts("Bye."); /*0x4008b5*/
  return 0; /*0x4008d3*/
}