// positive sp value has been detected, the output may be wrong!
void __fastcall __noreturn entry_start(__int64 a1, __int64 a2, void (*a3)(void))
{
  __int64 v3; // rax
  int v4; // esi
  __int64 v5; // [rsp-8h] [rbp-8h] BYREF
  char *retaddr; // [rsp+0h] [rbp+0h] BYREF

  v4 = v5; /*0x1149*/
  v5 = v3; /*0x1151*/
  _libc_start_main((int (*)(int, char **, char **))fmt_string_vuln, v4, &retaddr, (void (*)(void))init, fini, a3, &v5); /*0x1168*/
  __halt(); /*0x116e*/
}