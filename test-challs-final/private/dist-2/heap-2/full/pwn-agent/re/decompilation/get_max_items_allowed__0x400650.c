signed __int64 get_max_items_allowed()
{
  signed __int64 result; // rax

  result = &unk_602077 - &unk_602070; /*0x400656*/
  if ( (unsigned __int64)(&unk_602077 - &unk_602070) > 0xE ) /*0x400663*/
    return 0; /*0x400665*/
  return result; /*0x400680*/
}