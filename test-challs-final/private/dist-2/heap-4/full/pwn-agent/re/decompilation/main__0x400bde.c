void __fastcall __noreturn main(int a1, char **a2, char **a3)
{
  setvbuf(stdout, 0, 2, 0); /*0x400bff*/
  setvbuf(stdin, 0, 2, 0); /*0x400c1d*/
  while ( 1 )
  {
    printf("\nMenu:\n1. Add\n2. Show\n3. Delete\n4. Edit\n5. Exit\nChoice: ");
    switch ( (unsigned int)sub_400837() ) /*0x400c68*/
    {
      case 1u: /*0x400c68*/
        sub_400886(); /*0x400c6f*/
        break; /*0x400c74*/
      case 2u: /*0x400c68*/
        sub_400A90(); /*0x400c7b*/
        break; /*0x400c80*/
      case 3u: /*0x400c68*/
        sub_400B1B(); /*0x400c87*/
        break; /*0x400c8c*/
      case 4u: /*0x400c68*/
        sub_4009AE(); /*0x400c93*/
        break; /*0x400c98*/
      case 5u: /*0x400c68*/
        exit(0); /*0x400c9f*/
      default:
        puts("Invalid choice!"); /*0x400cab*/
        break; /*0x400cb1*/
    }
  }
}