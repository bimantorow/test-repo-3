__int64 __fastcall main(int a1, char **a2, char **a3)
{
  int placeholder_val; // [rsp+Ch] [rbp-84h] BYREF
  _BYTE shellcode_buf[128]; // [rsp+10h] [rbp-80h] BYREF

  placeholder_val = 10; /*0x11b8*/
  setvbuf(stdout, 0, 2, 0); /*0x11db*/
  setvbuf(stdin, 0, 2, 0); /*0x11f9*/
  printf("Address: %p\n", &placeholder_val);
  puts("Enter your shellcode:"); /*0x1226*/
  gets(shellcode_buf); /*0x1237*/
  puts("Thanks! Executing now..."); /*0x1246*/
  puts("Finishing Executing Shellcode. Exiting now..."); /*0x1255*/
  return 0; /*0x125f*/
}