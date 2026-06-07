int configure_io()
{
  return setvbuf(stdout, 0, 2, 0); /*0x400aed*/
}