int create_and_print_node()
{
  char node_next_placeholder; // [rsp+0h] [rbp-40h] BYREF
  char node2_buf[24]; // [rsp+8h] [rbp-38h] BYREF
  struct Node node_ptr; // [rsp+20h] [rbp-20h] BYREF

  node_ptr.next = &node_next_placeholder; /*0x8fb*/
  puts("(15 bytes) Text for node 1:  ");
  read_line(node_ptr.buffer, 0xFu); /*0x91b*/
  puts("(15 bytes) Text for node 2: ");
  read_line(node2_buf, 0xFu); /*0x93c*/
  puts("node1: ");
  print_node(&node_ptr); /*0x954*/
  return thank_user(); /*0x964*/
}