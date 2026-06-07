void __cdecl delete_trip()
{
  char buf[32]; // [rsp+0h] [rbp-30h] BYREF
  trip *tp; // [rsp+20h] [rbp-10h]
  ssize_t i; // [rsp+28h] [rbp-8h]

  printf("Which trip you want to delete: ");
  fgets(buf, 20, stdin); /*0x400cc9*/
  i = strtoul(buf, 0, 0); /*0x400ce4*/
  if ( tIndex > i ) /*0x400cf4*/
  {
    tp = trips[i]; /*0x400d0e*/
    if ( tIndex > 0 ) /*0x400d1a*/
      trips[i] = trips[--tIndex]; /*0x400d33*/
    free(tp->destination); /*0x400d54*/
    free(tp); /*0x400d60*/
  }
  else
  {
    puts("That trip is not there already."); /*0x400cfb*/
  }
}