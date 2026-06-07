__int64 handle_nodes_and_exit()
{
  char v1; // [rsp+0h] [rbp-40h] BYREF
  char v2[24]; // [rsp+8h] [rbp-38h] BYREF
  char *v3; // [rsp+20h] [rbp-20h] BYREF
  char v4[24]; // [rsp+28h] [rbp-18h] BYREF

  v3 = &v1; /*0x8fb*/
  puts("(15 bytes) Text for node 1:  ");
  readline(v4, 0xFu); /*0x91b*/
  puts("(15 bytes) Text for node 2: ");
  readline(v2, 0xFu); /*0x93c*/
  puts("node1: ");
  printNode((__int64)&v3); /*0x954*/
  return goodbye(); /*0x964*/
}