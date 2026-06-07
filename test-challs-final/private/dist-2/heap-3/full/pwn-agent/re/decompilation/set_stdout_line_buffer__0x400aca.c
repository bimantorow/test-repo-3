int set_stdout_line_buffer()
{
  return setvbuf(stdout, 0, 2, 0); /*0x400aed*/
}