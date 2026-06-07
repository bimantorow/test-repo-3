int __fastcall __noreturn main(int argc, const char **argv, const char **envp)
{
  __int64 caps_before; // rax
  unsigned __int64 number; // rax
  size_t alloc_size; // rax
  __int64 caps_remaining; // [rsp+8h] [rbp-28h]
  char *heap_ptr; // [rsp+10h] [rbp-20h]
  char *current_buf; // [rsp+18h] [rbp-18h]
  char *free_target; // [rsp+28h] [rbp-8h]

  setvbuf(stdout, 0, 2, 0); /*0xaa4*/
  setvbuf(stdin, 0, 2, 0); /*0xac2*/
  setvbuf(stderr, 0, 2, 0); /*0xae0*/
  printf("Here is system %p\n", &system); /*0xafb*/
  caps_remaining = 7; /*0xb00*/
  heap_ptr = 0; /*0xb08*/
  current_buf = 0; /*0xb10*/
  while ( caps_remaining )
  {
    caps_before = caps_remaining--; /*0xb1d*/
    printf("You have %llu caps!\n", caps_before); /*0xb38*/
    puts("[1] Malloc"); /*0xb44*/
    puts("[2] Free"); /*0xb50*/
    puts("[3] Write"); /*0xb5c*/
    puts("[4] Bye"); /*0xb68*/
    puts("Your choice: ");
    number = read_number(); /*0xb7e*/
    if ( number == 2 )
    {
      puts("Whats in a free: ");
      free_target = &heap_ptr[read_number()]; /*0xc03*/
      free(free_target); /*0xc0e*/
      if ( heap_ptr == current_buf ) /*0xc1b*/
        current_buf = 0; /*0xc1d*/
    }
    else if ( number > 2 )
    {
      if ( number == 3 )
      {
        puts("Read me in: ");
        read(0, current_buf, 8u); /*0xc44*/
      }
      else if ( number == 4 ) /*0xbac*/
      {
        exit_program(); /*0xc50*/
      }
    }
    else if ( number == 1 )
    {
      puts("How many: ");
      alloc_size = read_number(); /*0xbc8*/
      heap_ptr = (char *)malloc(alloc_size); /*0xbd5*/
      current_buf = heap_ptr; /*0xbdd*/
    }
    puts("BANG!"); /*0xc5f*/
  }
  exit_program(); /*0xc74*/
}