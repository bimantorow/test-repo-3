void __cdecl update_trip()
{
  char buf[24]; // [rsp+0h] [rbp-30h] BYREF
  ssize_t bytes_read; // [rsp+18h] [rbp-18h]
  trip *oldTrip; // [rsp+20h] [rbp-10h]
  ssize_t choice; // [rsp+28h] [rbp-8h]

  printf("Update trip: ");
  fgets(buf, 20, stdin); /*0x400c20*/
  choice = strtoul(buf, 0, 0); /*0x400c3b*/
  if ( tIndex > choice ) /*0x400c4b*/
  {
    oldTrip = trips[choice]; /*0x400c65*/
    bytes_read = read(0, oldTrip->destination, oldTrip->distance); /*0x400c88*/
    oldTrip->destination[bytes_read] = 0; /*0x400c9a*/
  }
  else
  {
    puts("No upcoming trip to update."); /*0x400c52*/
  }
}