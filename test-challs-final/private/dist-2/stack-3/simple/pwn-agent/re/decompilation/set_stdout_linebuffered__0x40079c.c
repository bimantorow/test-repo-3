int set_stdout_linebuffered()
{
  return setvbuf(stdout, 0, 2, 0); /*0x4007bf*/
}