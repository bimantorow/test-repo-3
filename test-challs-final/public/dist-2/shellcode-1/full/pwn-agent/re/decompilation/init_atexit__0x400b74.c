int init_atexit()
{
  return register_atexit_handler(1, 0xFFFF); /*0x400b87*/
}