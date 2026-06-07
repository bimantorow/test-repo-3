int __fastcall process_input_magic(__int64 a1, __int64 a2)
{
  FILE *v2; // rax

  if ( a1 == 0xCAFEBABECAFEBABELL && a2 == 0xDEADC0DEDEADC0DELL ) /*0x4011fc*/
  {
    puts("flag opened."); /*0x401208*/
    v2 = fopen("flag.txt", "r"); /*0x401221*/
    stream = v2; /*0x401226*/
  }
  else if ( a1 == 0x6767676767676767LL && a2 == 0x1337BEEF1337BEEFLL ) /*0x401250*/
  {
    puts("flag read."); /*0x40125c*/
    LODWORD(v2) = (unsigned int)fgets(byte_404080, 100, stream); /*0x40127a*/
  }
  else
  {
    LODWORD(v2) = 1111638594; /*0x401281*/
    if ( a1 == 0x4141414142424242LL ) /*0x40128f*/
    {
      LODWORD(v2) = 1145324612; /*0x401291*/
      if ( a2 == 0x4343434344444444LL ) /*0x40129f*/
        LODWORD(v2) = puts(byte_404080); /*0x4012ab*/
    }
  }
  return (int)v2; /*0x4012b3*/
}