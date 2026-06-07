int __fastcall main(int a1, char **a2, char **a3)
{
  char v4; // [rsp+Bh] [rbp-5h] BYREF
  int fd; // [rsp+Ch] [rbp-4h]

  setvbuf(stdout, 0, 2, 0); /*0x400a2e*/
  memset(g_highscore_display, 0, sizeof(g_highscore_display)); /*0x400a42*/
  memcpy(g_highscore_display, "Default Highscore ", 0x14u); /*0x400a56*/
  g_highscore = 64; /*0x400a5b*/
  fd = open("/dev/urandom", 0); /*0x400a79*/
  if ( fd == -1 ) /*0x400a80*/
    exit(1); /*0x400a87*/
  g_player = create_player(); /*0x400a96*/
  printf("Welcome %s\n", *(const char **)(g_player + 8)); /*0x400ab5*/
  do
  {
    process_round(g_player, (unsigned int)fd); /*0x400ac9*/
    printf("%s ", g_highscore_display); /*0x400add*/
    printf("score: %d\n", g_highscore);
    printf("Continue? "); /*0x400b03*/
    __isoc99_scanf(" %c", &v4); /*0x400b19*/
  }
  while ( v4 != 110 );
  return close(fd); /*0x400b38*/
}