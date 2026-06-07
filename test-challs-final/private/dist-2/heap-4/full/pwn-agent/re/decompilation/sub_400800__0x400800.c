void *sub_400800()
{
  void *result; // rax

  if ( !byte_602038 ) /*0x400807*/
  {
    result = sub_400790(); /*0x40080d*/
    byte_602038 = 1; /*0x400812*/
  }
  return result; /*0x40081a*/
}