int __fastcall main(int argc, const char **argv, const char **envp)
{
  char input[112]; // [rsp+10h] [rbp-70h] BYREF

  setvbuf(_bss_start, 0, 2, 0); /*0x4011e2*/
  setvbuf(stdin, 0, 2, 0); /*0x401200*/
  setvbuf(stderr, 0, 2, 0); /*0x40121e*/
  puts("Simulating loss..."); /*0x40122d*/
  lose("Simulating loss..."); /*0x401232*/
  printf("Hey you! GOT milk? "); /*0x401246*/
  fgets(input, 100, stdin); /*0x40125e*/
  printf("Your answer: ");
  printf(input);                                // Format-string vulnerability: user-controlled input used as printf format /*0x401283*/
  lose(input);                                  // Passes user input to lose(), which likely terminates execution /*0x401288*/
  return 0; /*0x401292*/
}