int __fastcall __noreturn main(int argc, const char **argv, const char **envp)
{
  unsigned int v3; // eax
  int argca; // [rsp+Ch] [rbp-14h] BYREF
  char choice[12]; // [rsp+10h] [rbp-10h] BYREF
  unsigned int choice_num; // [rsp+1Ch] [rbp-4h]

  argca = argc; /*0x400e02*/
  puts("\nHello! Welcome to trip management system. "); /*0x400e0a*/
  printf("%p \n", &argca); /*0x400e20*/
  puts("\nChoose an option: ");
  while ( 1 ) /*0x400ea2*/
  {
    while ( 1 ) /*0x400e34*/
    {
      puts("\n1. Add a trip "); /*0x400e34*/
      puts("2. Change a trip "); /*0x400e3e*/
      puts("3. Delete a trip "); /*0x400e48*/
      puts("4. Check a trip "); /*0x400e52*/
      printf("> "); /*0x400e61*/
      fflush(stdout); /*0x400e70*/
      fgets(choice, 4, stdin); /*0x400e88*/
      v3 = atoi(choice); /*0x400e94*/
      choice_num = v3; /*0x400e99*/
      if ( v3 != 2 ) /*0x400ea2*/
        break; /*0x400ea2*/
      change(); /*0x400ecd*/
    }
    if ( v3 > 2 ) /*0x400ea7*/
    {
      if ( v3 == 3 ) /*0x400eb3*/
      {
        delet(); /*0x400ed9*/
      }
      else if ( v3 == 4 ) /*0x400eb8*/
      {
        getTrip(); /*0x400ee5*/
      }
    }
    else if ( v3 == 1 ) /*0x400eac*/
    {
      add(); /*0x400ec1*/
    }
  }
}