int init_stdout_buffer()
{
  return setvbuf(_bss_start, 0, 2, 0); /*0x4005da*/
}