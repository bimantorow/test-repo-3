__int64 __fastcall guess_secret(int a1, char **a2, char **a3)
{
  _BYTE input_buf[10]; // [rsp+12h] [rbp-Eh] BYREF
  int secret_const; // [rsp+1Ch] [rbp-4h]

  setvbuf(stdout, 0, 2, 0); /*0x4011e2*/
  secret_const = -559038737; /*0x4011e7*/
  printf("Guess my secret! "); /*0x4011fd*/
  read(0, input_buf, 0x100u); /*0x401218*/
  if ( secret_const == -559038737 )
    puts("I guess you're not cool enough to see my secret"); /*0x401241*/
  else
    system("echo \"Wow! Here's a secret: \"; cat flag.txt");
  return 0; /*0x40124b*/
}