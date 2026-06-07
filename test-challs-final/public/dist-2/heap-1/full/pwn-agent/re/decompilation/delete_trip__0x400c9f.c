void __cdecl delete_trip()
{
  char input_buf[32]; // [rsp+0h] [rbp-30h] BYREF
  trip *target_trip; // [rsp+20h] [rbp-10h]
  ssize_t idx; // [rsp+28h] [rbp-8h]

  printf("Which trip you want to delete: ");
  fgets(input_buf, 20, stdin); /*0x400cc9*/
  idx = strtoul(input_buf, 0, 0); /*0x400ce4*/
  if ( g_trip_count > idx ) /*0x400cf4*/
  {
    target_trip = g_trips[idx]; /*0x400d0e*/
    if ( g_trip_count > 0 ) /*0x400d1a*/
      g_trips[idx] = g_trips[--g_trip_count]; /*0x400d33*/
    free(target_trip->destination); /*0x400d54*/
    free(target_trip); /*0x400d60*/
  }
  else
  {
    puts("That trip is not there already."); /*0x400cfb*/
  }
}