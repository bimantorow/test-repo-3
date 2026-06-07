int add_item()
{
  int v1; // ebx
  __int64 v2; // rbx

  if ( dword_602090 == dword_602060 ) /*0x400752*/
    return puts("Our shop is full."); /*0x40075b*/
  v1 = dword_602090; /*0x400765*/
  qword_6020A0[v1] = malloc(0x10u); /*0x40078a*/
  v2 = qword_6020A0[dword_602090]; /*0x4007a5*/
  *(_QWORD *)(v2 + 8) = malloc(0x20u); /*0x4007b3*/
  printf("Item name: ");
  __isoc99_scanf(" %[^\n]", *(_QWORD *)(qword_6020A0[dword_602090] + 8LL)); /*0x4007f6*/
  printf("Item price: ");
  __isoc99_scanf("%ld", qword_6020A0[dword_602090]); /*0x400836*/
  ++dword_602090; /*0x400844*/
  return puts("Item added successfully."); /*0x400856*/
}