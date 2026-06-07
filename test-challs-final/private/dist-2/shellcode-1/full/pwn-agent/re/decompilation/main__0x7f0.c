void __fastcall __noreturn main(int a1, char **a2, char **a3)
{
  int idx; // [rsp+Ch] [rbp-444h]
  __int64 syscall_num; // [rsp+10h] [rbp-440h] BYREF
  __int64 arg2; // [rsp+18h] [rbp-438h]
  __int64 arg3; // [rsp+20h] [rbp-430h]
  __int64 arg4; // [rsp+28h] [rbp-428h]
  __int64 arg5; // [rsp+30h] [rbp-420h]
  __int64 arg6; // [rsp+38h] [rbp-418h]
  __int64 arg7; // [rsp+40h] [rbp-410h]
  _BYTE input_buf[1016]; // [rsp+50h] [rbp-400h] BYREF
  unsigned __int64 stack_canary; // [rsp+448h] [rbp-8h]

  stack_canary = __readfsqword(0x28u); /*0x804*/
  setvbuf(stdout, 0, 2, 0); /*0x823*/
  printf("Address: %p\n", input_buf);
  while ( 1 )
  {
    printf("> "); /*0x84f*/
    __isoc99_scanf("%1000s", input_buf); /*0x86a*/
    for ( idx = 0; idx <= 6; ++idx )
    {
      printf("arg[%d]: ", idx);
      __isoc99_scanf("%ld", &syscall_num + idx); /*0x8ba*/
    }
    printf("syscall(%ld, %ld, %ld, %ld, %ld, %ld, %ld)\n", syscall_num, arg2, arg3, arg4, arg5, arg6, arg7); /*0x911*/
    syscall(syscall_num, arg2, arg3, arg4, arg5, arg6, arg7); /*0x958*/
  }
}