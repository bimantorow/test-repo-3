int disable_stdout_buffering()
{
  return setvbuf(_bss_start, 0, 2, 0); /*0x4005da*/
}