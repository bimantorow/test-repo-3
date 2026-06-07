void __noreturn exit_program()
{
  fwrite("Bye!", 1u, 4u, stdout); /*0xa6a*/
  malloc(0x38u); /*0xa74*/
  exit(0); /*0xa7e*/
}