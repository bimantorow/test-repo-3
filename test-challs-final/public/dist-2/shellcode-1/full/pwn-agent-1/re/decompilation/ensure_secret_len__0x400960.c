signed __int64 ensure_secret_len()
{
  signed __int64 result; // rax

  if ( !byte_6021B8 ) /*0x400967*/
  {
    result = compute_secret_len(); /*0x40096d*/
    byte_6021B8 = 1; /*0x400973*/
  }
  return result; /*0x40097a*/
}