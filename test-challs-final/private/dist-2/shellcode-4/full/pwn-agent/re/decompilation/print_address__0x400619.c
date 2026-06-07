int print_address()
{
  _BYTE v1[4]; // [rsp+Ch] [rbp-4h] BYREF

  return printf("address for you: %lx\n", v1);
}