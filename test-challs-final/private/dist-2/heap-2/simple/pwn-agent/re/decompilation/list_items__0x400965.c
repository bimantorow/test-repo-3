int list_items()
{
  int i; // [rsp+Ch] [rbp-4h]

  puts("\n==========================================="); /*0x400974*/
  puts("Item List"); /*0x400980*/
  for ( i = 0; i < dword_602090; ++i )
  {
    printf("Name: %s\n", *(const char **)(qword_6020A0[i] + 8LL));
    printf("Price: %ld\n", *(_QWORD *)qword_6020A0[i]);
    puts(byte_400D55); /*0x4009f4*/
  }
  return puts("===========================================\n"); /*0x400a15*/
}