int edit_item()
{
  int v1; // [rsp+Ch] [rbp-4h] BYREF

  if ( !dword_602090 ) /*0x40086d*/
    return puts("Our shop is empty."); /*0x400876*/
  printf("Item index (0 - %d): ", dword_602090 - 1);
  __isoc99_scanf("%d", &v1); /*0x4008af*/
  if ( v1 < 0 || v1 >= dword_602090 ) /*0x4008c6*/
    return puts("Item index not found."); /*0x4008cf*/
  printf("Item name: ");
  __isoc99_scanf(" %[^\n]", *(_QWORD *)(qword_6020A0[v1] + 8LL)); /*0x400915*/
  printf("Item price: ");
  __isoc99_scanf("%ld", qword_6020A0[v1]); /*0x400952*/
  return puts("Item edited successfully."); /*0x400963*/
}