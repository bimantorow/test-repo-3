int ask_initials_and_thank()
{
  char s[3]; // [rsp+Dh] [rbp-3h] BYREF

  puts("What are your initials?"); /*0x8b7*/
  fgets(s, 32, stdin); /*0x8cf*/
  return printf("Thanks %s\n", s); /*0x8ed*/
}