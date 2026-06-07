signed __int64 init_max_items_once()
{
  signed __int64 result; // rax

  if ( !byte_602088 ) /*0x4006d7*/
  {
    result = get_max_items_allowed(); /*0x4006dd*/
    byte_602088 = 1; /*0x4006e3*/
  }
  return result; /*0x4006ea*/
}