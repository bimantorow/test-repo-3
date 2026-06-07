__int64 check_stdout_address()
{
  __int64 result; // rax

  result = 6295655LL - (_QWORD)&stdout; /*0x400676*/
  if ( (unsigned __int64)(6295655LL - (_QWORD)&stdout) > 0xE ) /*0x400683*/
    return 0; /*0x400685*/
  return result; /*0x4006a0*/
}