// Sets stdin/stdout/stderr to be unbuffered.
int init_stdio_unbuffered()
{
  setvbuf(stdin, 0, 2, 0); /*0x4011d7*/
  setvbuf(stdout, 0, 2, 0); /*0x4011f5*/
  return setvbuf(stderr, 0, 2, 0); /*0x401219*/
}