signed __int64 get_flag_data_length()
{
  signed __int64 result; // rax

  result = &unk_6020BF - &unk_6020B8; /*0x400956*/
  if ( (unsigned __int64)(&unk_6020BF - &unk_6020B8) > 0xE ) /*0x400963*/
    return 0; /*0x400967*/
  return result; /*0x400965*/
}