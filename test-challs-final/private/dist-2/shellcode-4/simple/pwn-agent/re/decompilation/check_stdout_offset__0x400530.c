__int64 check_stdout_offset()
{
  __int64 result; // rax

  result = 6295623LL - (_QWORD)&stdout; /*0x400536*/
  if ( (unsigned __int64)(6295623LL - (_QWORD)&stdout) > 0xE ) /*0x400543*/
    return 0; /*0x400545*/
  return result; /*0x400560*/
}