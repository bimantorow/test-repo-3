int __fastcall print_node(struct Node *node)
{
  return printf("node.next: %p\nnode.buffer: %s\n", node->next, node->buffer);
}