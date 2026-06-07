__int64 __fastcall handle_user_input(int a1, char **a2, char **a3)
{
  char user_input[24]; // [rsp+0h] [rbp-20h] BYREF
  _DWORD *check_ptr; // [rsp+18h] [rbp-8h]

  setvbuf(stdout, 0, 2, 0); /*0x8f1*/
  check_ptr = malloc(0xAu); /*0x900*/
  *check_ptr = 5; /*0x908*/
  puts("Are you ready kids?"); /*0x915*/
  __isoc99_scanf("%15s", user_input); /*0x92d*/
  printf("Your input: ");
  printf(user_input); /*0x94f*/
  putchar(10); /*0x959*/
  if ( *check_ptr == 1337 ) /*0x969*/
    system("echo \"Hi, here is your flag\"; cat flag.txt"); /*0x972*/
  else
    puts("I can't hear you..."); /*0x980*/
  return 0; /*0x98a*/
}