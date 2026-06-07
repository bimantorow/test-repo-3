int edit_chunk()
{
  unsigned int idx; // [rsp+4h] [rbp-Ch]

  printf("Enter idx: ");
  idx = read_int(); /*0x4009d1*/
  if ( idx > 9 || !g_chunks[idx] ) /*0x4009f4*/
    return puts("Invalid index or chunk doesn't exist!"); /*0x400a04*/
  printf("Enter content: ");
  *(_BYTE *)(g_chunks[idx] + read(0, (void *)g_chunks[idx], g_chunk_sizes[idx])) = 0; /*0x400a7f*/
  return puts("Chunk edited"); /*0x400a8e*/
}