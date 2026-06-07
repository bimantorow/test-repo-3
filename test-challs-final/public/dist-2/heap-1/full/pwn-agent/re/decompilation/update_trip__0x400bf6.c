void __cdecl update_trip()
{
  char input_buf[24]; // [rsp+0h] [rbp-30h] BYREF
  ssize_t read_bytes; // [rsp+18h] [rbp-18h]
  trip *old_trip; // [rsp+20h] [rbp-10h]
  ssize_t idx; // [rsp+28h] [rbp-8h]

  printf("Update trip: ");
  fgets(input_buf, 20, stdin); /*0x400c20*/
  idx = strtoul(input_buf, 0, 0); /*0x400c3b*/
  if ( g_trip_count > idx ) /*0x400c4b*/
  {
    old_trip = g_trips[idx]; /*0x400c65*/
    read_bytes = read(0, old_trip->destination, old_trip->distance); /*0x400c88*/
    old_trip->destination[read_bytes] = 0; /*0x400c9a*/
  }
  else
  {
    puts("No upcoming trip to update."); /*0x400c52*/
  }
}