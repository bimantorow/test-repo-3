int __fastcall register_atexit_handler_if_requested(int a1, int a2)
{
  int result; // eax

  if ( a1 == 1 && a2 == 0xFFFF ) /*0x400b51*/
  {
    std::ios_base::Init::Init((std::ios_base::Init *)&unk_6021B9); /*0x400b58*/
    return __cxa_atexit(std::ios_base::Init::~Init, &unk_6021B9, &unk_602070); /*0x400b6c*/
  }
  return result; /*0x400b72*/
}