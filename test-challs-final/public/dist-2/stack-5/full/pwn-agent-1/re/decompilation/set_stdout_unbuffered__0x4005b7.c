int set_stdout_unbuffered()
{
  return setvbuf(_bss_start, 0, 2, 0); /*0x4005da*/
}