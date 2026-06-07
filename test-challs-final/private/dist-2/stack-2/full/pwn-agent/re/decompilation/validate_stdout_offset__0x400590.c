__int64 validate_stdout_offset()
{
  __int64 result; // rax

  result = 6295639LL - (_QWORD)&stdout; /*0x400596*/
  if ( (unsigned __int64)(6295639LL - (_QWORD)&stdout) > 0xE ) /*0x4005a3*/
    return 0; /*0x4005a5*/
  return result; /*0x4005c0*/
}