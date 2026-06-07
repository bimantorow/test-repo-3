__int64 sigreturn_stub()
{
  __int64 result; // rax

  result = 15; /*0x400180*/
  __asm { syscall; LINUX - sys_rt_sigreturn } /*0x400185*/
  return result; /*0x400188*/
}