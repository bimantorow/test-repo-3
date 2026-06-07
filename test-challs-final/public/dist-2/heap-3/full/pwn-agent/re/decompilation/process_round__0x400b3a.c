void __fastcall process_round(Player *player, int fd)
{
  char guess_char; // [rsp+1Ah] [rbp-46h] BYREF
  char rename_resp; // [rsp+1Bh] [rbp-45h] BYREF
  int attempts_left; // [rsp+1Ch] [rbp-44h]
  int correct_guesses; // [rsp+20h] [rbp-40h]
  int v6; // [rsp+24h] [rbp-3Ch]
  int prev_correct; // [rsp+28h] [rbp-38h]
  int new_name_len; // [rsp+2Ch] [rbp-34h]
  unsigned __int64 idx_i; // [rsp+30h] [rbp-30h]
  unsigned __int64 i; // [rsp+38h] [rbp-28h]
  unsigned __int64 idx_j; // [rsp+40h] [rbp-20h]
  void *enc_buf; // [rsp+48h] [rbp-18h]
  void *new_name_buf; // [rsp+50h] [rbp-10h]
  char *newline_ptr; // [rsp+58h] [rbp-8h]

  v6 = *(_DWORD *)&player->guessed[4]; /*0x400b50*/
  enc_buf = malloc(v6); /*0x400b60*/
  if ( enc_buf )
  {
    read(fd, enc_buf, v6); /*0x400b81*/
    for ( idx_i = 0; v6 - 1 > idx_i; ++idx_i ) /*0x400b86*/
    {
      *((_BYTE *)enc_buf + idx_i) ^= *(_BYTE *)(*(_QWORD *)&player->guessed[8] + idx_i); /*0x400bbd*/
      *((_BYTE *)enc_buf + idx_i) = *((_BYTE *)enc_buf + idx_i) % 0x1Au + 97; /*0x400c00*/
    }
    attempts_left = 3; /*0x400c19*/
    correct_guesses = 0; /*0x400c20*/
    guess_char = 95; /*0x400c27*/
    while ( attempts_left > 0 ) /*0x400dc5*/
    {
      for ( i = 0; v6 - 1 > i; ++i ) /*0x400c30*/
      {
        if ( *((_BYTE *)&player[-1] + *((char *)enc_buf + i) - 1) ) /*0x400c54*/
          write(1, (char *)enc_buf + i, 1u); /*0x400c75*/
        else
          write(1, "_", 1u); /*0x400c8b*/
      }
      write(1, "\n", 1u); /*0x400cb2*/
      __isoc99_scanf(" %c", &guess_char); /*0x400cc8*/
      if ( guess_char <= 96 || guess_char > 122 || *((_BYTE *)&player[-1] + guess_char - 1) ) /*0x400d00*/
      {
        puts("nope"); /*0x400d0e*/
        --attempts_left; /*0x400d13*/
      }
      else
      {
        prev_correct = correct_guesses; /*0x400d1f*/
        for ( idx_j = 0; v6 - 1 > idx_j; ++idx_j ) /*0x400d22*/
        {
          if ( *((_BYTE *)enc_buf + idx_j) == guess_char ) /*0x400d40*/
          {
            *((_BYTE *)&player[-1] + guess_char - 1) = 1; /*0x400d52*/
            ++correct_guesses; /*0x400d57*/
          }
        }
        if ( prev_correct == correct_guesses ) /*0x400d74*/
          --attempts_left; /*0x400d76*/
        if ( v6 - 1 <= correct_guesses ) /*0x400d83*/
        {
          *(_DWORD *)player->guessed = (int)((double)(v6 - 1) * 0.25 * 32.0 + (double)*(int *)player->guessed); /*0x400dbd*/
          goto LABEL_28; /*0x400dbf*/
        }
      }
    }
    *(_DWORD *)player->guessed = (int)((double)(v6 - 1) * 0.25 * (double)correct_guesses /*0x400e00*/
                                     + (double)*(int *)player->guessed);
LABEL_28:
    if ( *(_DWORD *)player->guessed > g_highscore )
    {
      puts("High score! change name?"); /*0x400e1b*/
      __isoc99_scanf(" %c", &rename_resp); /*0x400e31*/
      if ( rename_resp == 121 ) /*0x400e3c*/
      {
        new_name_buf = malloc(0xF8u); /*0x400e4c*/
        memset(new_name_buf, 0, 0xF8u); /*0x400e61*/
        new_name_len = read(0, new_name_buf, 0xF8u); /*0x400e7c*/
        *(_DWORD *)&player->guessed[4] = new_name_len; /*0x400e86*/
        newline_ptr = strchr((const char *)new_name_buf, 10); /*0x400e9a*/
        if ( newline_ptr ) /*0x400ea3*/
          *newline_ptr = 0; /*0x400ea9*/
        memcpy(*(void **)&player->guessed[8], new_name_buf, new_name_len); /*0x400ec4*/
        free(new_name_buf); /*0x400ed0*/
      }
      snprintf(g_highscore_display, 0x200u, "Highest player: %s", *(const char **)&player->guessed[8]);
      g_highscore = *(_DWORD *)player->guessed; /*0x400eff*/
    }
    memset(&player->guessed[16], 0, 0x1Au); /*0x400f1a*/
    free(enc_buf); /*0x400f26*/
  }
}