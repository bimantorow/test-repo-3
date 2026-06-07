signed __int64 sub_400960()
{
  signed __int64 result; // rax

  if ( !byte_6021B8 ) /*0x400967*/
  {
    result = calc_init_func_count(); /*0x40096d*/
    byte_6021B8 = 1; /*0x400973*/
  }
  return result; /*0x40097a*/
}