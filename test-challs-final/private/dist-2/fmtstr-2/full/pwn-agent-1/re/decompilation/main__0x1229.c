__int64 __fastcall main(int a1, char **a2, char **a3)
{
  FILE *stream; // [rsp+8h] [rbp-98h]
  char s[64]; // [rsp+10h] [rbp-90h] BYREF
  char buf[72]; // [rsp+50h] [rbp-50h] BYREF
  unsigned __int64 stack_canary; // [rsp+98h] [rbp-8h]

  stack_canary = __readfsqword(0x28u); /*0x1241*/
  setvbuf(stdout, 0, 2, 0); /*0x1260*/
  stream = fopen("flag.txt", "r"); /*0x1278*/
  if ( !stream ) /*0x1287*/
  {
    puts("File can't be opened "); /*0x1290*/
    exit(0); /*0x129a*/
  }
  fgets(s, 50, stream); /*0x12b5*/
  printf("Input your name: ");
  read(0, buf, 0x40u); /*0x12e1*/
  printf("Hello "); /*0x12f2*/
  printf(buf); /*0x1303*/
  return 0; /*0x1321*/
}