int delete_chunk()
{
  unsigned int idx; // [rsp+Ch] [rbp-4h]

  printf("Enter idx: ");
  idx = read_int(); /*0x400b3e*/
  if ( idx > 9 || !g_chunks[idx] ) /*0x400b61*/
    return puts("Invalid index or chunk doesn't exist!"); /*0x400b71*/
  free((void *)g_chunks[idx]); /*0x400b93*/
  g_chunks[idx] = 0; /*0x400bac*/
  g_chunk_sizes[idx] = 0; /*0x400bc8*/
  return puts("Chunk deleted"); /*0x400bdc*/
}