void __cdecl view_trip()
{
  char choice[16]; // [rsp+0h] [rbp-20h] BYREF
  ssize_t i; // [rsp+18h] [rbp-8h]

  puts("Which trip you want to view? "); /*0x400d74*/
  putchar(62); /*0x400d7e*/
  fgets(choice, 4, stdin); /*0x400d96*/
  i = strtoul(choice, 0, 0); /*0x400db1*/
  if ( tIndex > i ) /*0x400dc1*/
    printf("%s \n", trips[i]->destination); /*0x400df3*/
  else
    puts("No trip in here. "); /*0x400dc8*/
}