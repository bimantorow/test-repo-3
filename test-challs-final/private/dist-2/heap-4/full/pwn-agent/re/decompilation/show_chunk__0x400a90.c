int show_chunk()
{
  unsigned int idx; // [rsp+Ch] [rbp-4h]

  printf("Enter idx: ");
  idx = read_int(); /*0x400ab3*/
  if ( idx <= 9 && g_chunks[idx] )
    return printf("Content: %s\n", (const char *)g_chunks[idx]);
  else
    return puts("Invalid index or chunk doesn't exist!"); /*0x400ae6*/
}