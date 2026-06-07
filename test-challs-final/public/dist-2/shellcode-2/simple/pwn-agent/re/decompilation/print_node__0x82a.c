int __fastcall print_node(__int64 a1)
{
  return printf("node.next: %p\nnode.buffer: %s\n", *(const void **)a1, (const char *)(a1 + 8));
}