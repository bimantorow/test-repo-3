void __cdecl view_trip()
{
  char input_buf[16]; // [rsp+0h] [rbp-20h] BYREF
  ssize_t idx; // [rsp+18h] [rbp-8h]

  puts("Which trip you want to view? "); /*0x400d74*/
  putchar(62); /*0x400d7e*/
  fgets(input_buf, 4, stdin); /*0x400d96*/
  idx = strtoul(input_buf, 0, 0); /*0x400db1*/
  if ( g_trip_count > idx ) /*0x400dc1*/
    printf("%s \n", g_trips[idx]->destination); /*0x400df3*/
  else
    puts("No trip in here. "); /*0x400dc8*/
}