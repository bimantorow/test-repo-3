__int64 maybe_initialize()
{
  __int64 result; // rax

  if ( !g_initialized_flag ) /*0x4005b7*/
  {
    result = sub_400530(); /*0x4005bd*/
    g_initialized_flag = 1; /*0x4005c3*/
  }
  return result; /*0x4005ca*/
}