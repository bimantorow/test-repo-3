unsigned __int64 add_chunk()
{
  unsigned int idx; // [rsp+Ch] [rbp-14h]
  size_t size; // [rsp+10h] [rbp-10h] BYREF
  unsigned __int64 canary; // [rsp+18h] [rbp-8h]

  canary = __readfsqword(0x28u); /*0x400897*/
  printf("Enter idx: ");
  idx = read_int(); /*0x4008b8*/
  if ( idx < 0xA )
  {
    if ( g_chunks[idx] )
    {
      puts("Chunk already exists at this index!"); /*0x4008fc*/
    }
    else
    {
      printf("Enter size: ");
      __isoc99_scanf("%zu", &size); /*0x40092a*/
      if ( size > 0x40F && size <= 0x1000 ) /*0x400945*/
      {
        g_chunks[idx] = malloc(size); /*0x400978*/
        g_chunk_sizes[idx] = size; /*0x400994*/
      }
      else
      {
        puts("Invalid size!"); /*0x40094e*/
      }
    }
  }
  else
  {
    puts("Invalid index!"); /*0x4008ce*/
  }
  return __readfsqword(0x28u) ^ canary; /*0x4009ac*/
}