__int64 __fastcall main(int a1, char **a2, char **a3)
{
  FILE *file_stream; // [rsp+8h] [rbp-98h]
  char flag_line[64]; // [rsp+10h] [rbp-90h] BYREF
  char user_input[72]; // [rsp+50h] [rbp-50h] BYREF
  unsigned __int64 stack_cookie; // [rsp+98h] [rbp-8h]

  stack_cookie = __readfsqword(0x28u); /*0x1241*/
  setvbuf(stdout, 0, 2, 0); /*0x1260*/
  file_stream = fopen("flag.txt", "r"); /*0x1278*/
  if ( !file_stream ) /*0x1287*/
  {
    puts("File can't be opened "); /*0x1290*/
    exit(0); /*0x129a*/
  }
  fgets(flag_line, 50, file_stream); /*0x12b5*/
  printf("Input your name: ");
  read(0, user_input, 0x40u); /*0x12e1*/
  printf("Hello "); /*0x12f2*/
  printf(user_input);                           // Echo user input via printf (format string vulnerability) /*0x1303*/
  return 0; /*0x1321*/
}