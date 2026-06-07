int set_stdout_line_buffered()
{
  return setvbuf(stdout, 0, 2, 0); /*0x4007bf*/
}