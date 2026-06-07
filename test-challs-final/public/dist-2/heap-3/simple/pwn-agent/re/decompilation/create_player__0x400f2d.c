Player *create_player()
{
  int bytes_read; // [rsp+Ch] [rbp-124h]
  char *newline_ptr; // [rsp+10h] [rbp-120h]
  char *name_buf; // [rsp+10h] [rbp-120h]
  Player *player_struct; // [rsp+18h] [rbp-118h]
  char s[248]; // [rsp+20h] [rbp-110h] BYREF
  unsigned __int64 v6; // [rsp+118h] [rbp-18h]

  v6 = __readfsqword(0x28u); /*0x400f42*/
  write(1, "What's your name?\n", 0x12u); /*0x400f57*/
  memset(s, 0, sizeof(s)); /*0x400f70*/
  bytes_read = read(0, s, 0xF7u); /*0x400f8e*/
  newline_ptr = strchr(s, 10); /*0x400fa8*/
  if ( newline_ptr ) /*0x400fb7*/
    *newline_ptr = 0; /*0x400fc0*/
  name_buf = (char *)malloc(bytes_read); /*0x400fd3*/
  player_struct = (Player *)malloc(0x80u); /*0x400fe4*/
  memset(player_struct, 0, 0x80u); /*0x400fff*/
  player_struct->name = name_buf; /*0x401012*/
  player_struct->name_len = bytes_read; /*0x401023*/
  memcpy(player_struct->name, s, bytes_read); /*0x401047*/
  return player_struct; /*0x401067*/
}