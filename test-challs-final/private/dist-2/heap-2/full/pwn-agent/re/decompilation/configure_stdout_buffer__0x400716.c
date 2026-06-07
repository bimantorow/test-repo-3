int configure_stdout_buffer()
{
  return setvbuf(stdout, 0, 2, 0); /*0x400739*/
}