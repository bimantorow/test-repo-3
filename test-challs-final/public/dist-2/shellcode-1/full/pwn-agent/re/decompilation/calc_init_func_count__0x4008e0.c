signed __int64 calc_init_func_count()
{
  signed __int64 result; // rax

  result = &unk_60207F - &unk_602078; /*0x4008e6*/
  if ( (unsigned __int64)(&unk_60207F - &unk_602078) > 0xE ) /*0x4008f3*/
    return 0; /*0x4008f5*/
  return result; /*0x400910*/
}