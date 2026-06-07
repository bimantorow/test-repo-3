int __fastcall run_user_code(int argc, const char **argv, const char **envp)
{
  _QWORD v4[3]; // [rsp+8h] [rbp-18h] BYREF

  v4[2] = __readfsqword(0x28u); /*0x40073b*/
  setvbuf(stdout, 0, 2, 0); /*0x40075a*/
  setvbuf(stdin, 0, 2, 0); /*0x400778*/
  fflush(stdout); /*0x400787*/
  fflush(stdin); /*0x400796*/
  printf("Aim carefully.... "); /*0x4007a7*/
  __isoc99_scanf("%lx", v4); /*0x4007bf*/
  v4[1] = v4[0]; /*0x4007c8*/
  ((void (*)(void))v4[0])(); /*0x4007d0*/
  return 0; /*0x4007eb*/
}