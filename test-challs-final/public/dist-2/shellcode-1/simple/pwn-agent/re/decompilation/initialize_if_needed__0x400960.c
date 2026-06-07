signed __int64 initialize_if_needed()
{
  signed __int64 result; // rax

  if ( !byte_6021B8 ) /*0x400967*/
  {
    result = check_secret_size(); /*0x40096d*/
    byte_6021B8 = 1; /*0x400973*/
  }
  return result; /*0x40097a*/
}