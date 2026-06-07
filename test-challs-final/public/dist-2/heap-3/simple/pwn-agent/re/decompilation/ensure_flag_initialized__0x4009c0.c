signed __int64 ensure_flag_initialized()
{
  signed __int64 result; // rax

  if ( !byte_6020C8 ) /*0x4009c7*/
  {
    result = sub_400950(); /*0x4009cd*/
    byte_6020C8 = 1; /*0x4009d3*/
  }
  return result; /*0x4009da*/
}