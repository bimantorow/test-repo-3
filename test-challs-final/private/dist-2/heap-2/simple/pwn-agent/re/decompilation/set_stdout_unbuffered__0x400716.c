int set_stdout_unbuffered()
{
  return setvbuf(stdout, 0, 2, 0); /*0x400739*/
}