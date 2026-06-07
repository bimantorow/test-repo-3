// positive sp value has been detected, the output may be wrong!
void __fastcall __noreturn entry_point(__int64 a1, __int64 a2, void (*a3)(void))
{
  __int64 v3; // rax
  int v4; // esi
  __int64 v5; // [rsp-8h] [rbp-8h] BYREF
  char *retaddr; // [rsp+0h] [rbp+0h] BYREF

  v4 = v5; /*0x7a5*/
  v5 = v3; /*0x7ad*/
  _libc_start_main( /*0x7c4*/
    (int (*)(int, char **, char **))format_string_vuln,
    v4,
    &retaddr,
    (void (*)(void))init,
    fini,
    a3,
    &v5);
  __halt(); /*0x7ca*/
}