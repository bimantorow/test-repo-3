__int64 __fastcall main_prompt(int a1, char **a2, char **a3)
{
  char format[28]; // [rsp+10h] [rbp-20h] BYREF
  int v5; // [rsp+2Ch] [rbp-4h] BYREF

  setvbuf(stdout, 0, 2, 0); /*0x8a8*/
  v5 = 5; /*0x8ad*/
  puts("Enter a number (Max 10 digits)"); /*0x8bb*/
  __isoc99_scanf("%10s", format); /*0x8d3*/
  printf("Your input, hack_me: ");
  printf(format, &v5); /*0x8fc*/
  putchar(10); /*0x906*/
  if ( v5 <= 5 ) /*0x911*/
    puts("Ok thanks"); /*0x928*/
  else
    system("echo \"Hi, here is your flag\"; cat flag.txt"); /*0x91a*/
  return 0; /*0x932*/
}