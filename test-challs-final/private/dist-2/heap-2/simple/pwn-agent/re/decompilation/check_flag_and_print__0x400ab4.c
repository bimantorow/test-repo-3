int check_flag_and_print()
{
  if ( qword_602098 == qword_602068 ) /*0x400ac9*/
    return system("cat flag.txt"); /*0x400ae0*/
  else
    return puts("You don't achieve the target yet. Try to sell some items first."); /*0x400ad2*/
}