Player *__fastcall create_player()
{
  int v1; // [rsp+Ch] [rbp-124h]
  char *v2; // [rsp+10h] [rbp-120h]
  char *v3; // [rsp+10h] [rbp-120h]
  Player *v4; // [rsp+18h] [rbp-118h]
  char s[248]; // [rsp+20h] [rbp-110h] BYREF
  unsigned __int64 v6; // [rsp+118h] [rbp-18h]

  v6 = __readfsqword(0x28u); /*0x400f42*/
  write(1, "What's your name?\n", 0x12u); /*0x400f57*/
  memset(s, 0, sizeof(s)); /*0x400f70*/
  v1 = read(0, s, 0xF7u); /*0x400f8e*/
  v2 = strchr(s, 10); /*0x400fa8*/
  if ( v2 ) /*0x400fb7*/
    *v2 = 0; /*0x400fc0*/
  v3 = (char *)malloc(v1); /*0x400fd3*/
  v4 = (Player *)malloc(0x80u); /*0x400fe4*/
  memset(v4, 0, 0x80u); /*0x400fff*/
  v4->? = v3; /*0x401012*/
  v4->? = v1; /*0x401023*/
  memcpy(v4->?, s, v1); /*0x401047*/
  return v4; /*0x401067*/
}