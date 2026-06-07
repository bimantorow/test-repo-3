int __fastcall main(int argc, const char **argv, const char **envp)
{
  setvbuf(_bss_start, 0, 2, 0); /*0x983*/
  setvbuf(stdin, 0, 2, 0); /*0x9a1*/
  puts("Linked lists are great! \nThey let you chain pieces of data together.\n"); /*0x9ad*/
  nononode(); /*0x9b7*/
  return 0; /*0x9c1*/
}