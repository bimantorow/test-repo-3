int trigger_atexit_registration()
{
  return register_atexit_handler_if_requested(1, 0xFFFF); /*0x400b87*/
}