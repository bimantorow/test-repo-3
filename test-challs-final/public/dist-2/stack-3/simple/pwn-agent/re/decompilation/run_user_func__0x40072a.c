int __fastcall run_user_func(int argc, const char **argv, const char **envp)
{
  _QWORD addr_buf[3]; // [rsp+8h] [rbp-18h] BYREF

  addr_buf[2] = __readfsqword(0x28u); /*0x40073b*/
  setvbuf(stdout, 0, 2, 0);                     // Set stdout to line-buffered /*0x40075a*/
  setvbuf(stdin, 0, 2, 0);                      // Set stdin to line-buffered /*0x400778*/
  fflush(stdout); /*0x400787*/
  fflush(stdin); /*0x400796*/
  printf("Aim carefully.... ");                 // Print prompt for address input /*0x4007a7*/
  __isoc99_scanf("%lx", addr_buf);              // Read a user-controlled address (hex) into addr_buf[0] /*0x4007bf*/
  addr_buf[1] = addr_buf[0]; /*0x4007c8*/
  ((void (*)(void))addr_buf[0])();              // Invoke the user-supplied address as a function (potential code execution) /*0x4007d0*/
  return 0; /*0x4007eb*/
}