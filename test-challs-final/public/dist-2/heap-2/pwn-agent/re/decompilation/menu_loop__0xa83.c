int __fastcall __noreturn menu_loop(int argc, const char **argv, const char **envp)
{
  __int64 caps; // rax
  unsigned __int64 choice; // rax
  size_t alloc_size; // rax
  __int64 caps_remaining; // [rsp+8h] [rbp-28h]
  char *heap_ptr; // [rsp+10h] [rbp-20h]
  char *active_buf; // [rsp+18h] [rbp-18h]
  char *free_target; // [rsp+28h] [rbp-8h]

  setvbuf(stdout, 0, 2, 0); /*0xaa4*/
  setvbuf(stdin, 0, 2, 0); /*0xac2*/
  setvbuf(stderr, 0, 2, 0); /*0xae0*/
  printf("Here is system %p\n", &system); /*0xafb*/
  caps_remaining = 7; /*0xb00*/
  heap_ptr = 0; /*0xb08*/
  active_buf = 0; /*0xb10*/
  while ( caps_remaining )
  {
    caps = caps_remaining--; /*0xb1d*/
    printf("You have %llu caps!\n", caps); /*0xb38*/
    puts("[1] Malloc"); /*0xb44*/
    puts("[2] Free"); /*0xb50*/
    puts("[3] Write"); /*0xb5c*/
    puts("[4] Bye"); /*0xb68*/
    puts("Your choice: ");
    choice = read_num(); /*0xb7e*/
    if ( choice == 2 )
    {
      puts("Whats in a free: ");
      free_target = &heap_ptr[read_num()]; /*0xc03*/
      free(free_target); /*0xc0e*/
      if ( heap_ptr == active_buf ) /*0xc1b*/
        active_buf = 0; /*0xc1d*/
    }
    else if ( choice > 2 )
    {
      if ( choice == 3 )
      {
        puts("Read me in: ");
        read(0, active_buf, 8u); /*0xc44*/
      }
      else if ( choice == 4 ) /*0xbac*/
      {
        terminate(); /*0xc50*/
      }
    }
    else if ( choice == 1 )
    {
      puts("How many: ");
      alloc_size = read_num(); /*0xbc8*/
      heap_ptr = (char *)malloc(alloc_size); /*0xbd5*/
      active_buf = heap_ptr; /*0xbdd*/
    }
    puts("BANG!"); /*0xc5f*/
  }
  terminate(); /*0xc74*/
}