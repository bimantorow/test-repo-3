__int64 __fastcall interactive_average(__int64 a1, char **a2, char **a3)
{
  int i; // [rsp+2Ch] [rbp-44h]
  double v5[5]; // [rsp+30h] [rbp-40h] BYREF
  _BYTE v6[10]; // [rsp+5Eh] [rbp-12h] BYREF
  unsigned __int64 v7; // [rsp+68h] [rbp-8h]

  v7 = __readfsqword(0x28u); /*0x4007d9*/
  set_stdout_line_buffered(a1, a2, a3); /*0x4007e4*/
  puts("How many times?"); /*0x4007f0*/
  __isoc99_scanf("%d", &g_iteration_count); /*0x400808*/
  for ( i = 0; i < g_iteration_count; ++i ) /*0x40080d*/
  {
    __isoc99_scanf("%lf", &v5[i]); /*0x400836*/
    *(double *)&g_cumulative_sum = *(double *)&g_cumulative_sum + v5[i]; /*0x400852*/
  }
  printf("Result: %a\n\n", *(double *)&g_cumulative_sum);
  puts("Say something:"); /*0x400891*/
  __isoc99_scanf("%s", v6); /*0x4008a9*/
  puts("Bye."); /*0x4008b5*/
  return 0; /*0x4008d3*/
}