int __fastcall main(int a1, char **a2, char **a3)
{
  char continue_char; // [rsp+Bh] [rbp-5h] BYREF
  int urandom_fd; // [rsp+Ch] [rbp-4h]

  setvbuf(stdout, 0, 2, 0); /*0x400a2e*/
  memset(display_buf, 0, sizeof(display_buf)); /*0x400a42*/
  memcpy(display_buf, "Default Highscore ", 0x14u); /*0x400a56*/
  high_score = 64; /*0x400a5b*/
  urandom_fd = open("/dev/urandom", 0); /*0x400a79*/
  if ( urandom_fd == -1 ) /*0x400a80*/
    exit(1); /*0x400a87*/
  player_ptr = (struct Player *)create_player(); /*0x400a96*/
  printf("Welcome %s\n", player_ptr->name); /*0x400ab5*/
  do
  {
    guess_round((__int64)player_ptr, urandom_fd); /*0x400ac9*/
    printf("%s ", display_buf); /*0x400add*/
    printf("score: %d\n", high_score);
    printf("Continue? "); /*0x400b03*/
    __isoc99_scanf(" %c", &continue_char); /*0x400b19*/
  }
  while ( continue_char != 110 );
  return close(urandom_fd); /*0x400b38*/
}