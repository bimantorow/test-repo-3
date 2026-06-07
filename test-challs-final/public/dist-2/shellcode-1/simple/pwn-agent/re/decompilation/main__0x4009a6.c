__int64 __fastcall main(int a1, char **a2, char **a3)
{
  __int64 v3; // rax
  __int64 v4; // rax
  __int64 v5; // rax
  __int64 v6; // rax
  __int64 v7; // rax
  __int64 v8; // rax
  __int64 v9; // rax
  __int64 v10; // rax
  __int64 v11; // rax
  __int64 v12; // rax
  _BYTE buf[32]; // [rsp+0h] [rbp-20h] BYREF

  setvbuf(stdout, 0, 2, 0); /*0x4009c7*/
  setvbuf(stdin, 0, 2, 0); /*0x4009e5*/
  v3 = std::operator<<<std::char_traits<char>>(&std::cout, "[*]Welcome DropShip Pilot..."); /*0x4009f4*/
  std::ostream::operator<<(v3, &std::endl<char,std::char_traits<char>>); /*0x400a01*/
  v4 = std::operator<<<std::char_traits<char>>(&std::cout, "[*]I am your assitant A.I...."); /*0x400a10*/
  std::ostream::operator<<(v4, &std::endl<char,std::char_traits<char>>); /*0x400a1d*/
  v5 = std::operator<<<std::char_traits<char>>(&std::cout, "[*]I will be guiding you through the tutorial...."); /*0x400a2c*/
  std::ostream::operator<<(v5, &std::endl<char,std::char_traits<char>>); /*0x400a39*/
  v6 = std::operator<<<std::char_traits<char>>( /*0x400a48*/
         &std::cout,
         "[*]As a first step, lets learn how to land at the designated location....");
  std::ostream::operator<<(v6, &std::endl<char,std::char_traits<char>>); /*0x400a55*/
  v7 = std::operator<<<std::char_traits<char>>( /*0x400a64*/
         &std::cout,
         "[*]Your mission is to lead the dropship to the right location and execute sequence of instructions to save Marines & Medics...");
  std::ostream::operator<<(v7, &std::endl<char,std::char_traits<char>>); /*0x400a71*/
  v8 = std::operator<<<std::char_traits<char>>(&std::cout, "[*]Good Luck Pilot!...."); /*0x400a80*/
  std::ostream::operator<<(v8, &std::endl<char,std::char_traits<char>>); /*0x400a8d*/
  v9 = std::operator<<<std::char_traits<char>>(&std::cout, "[*]Location:"); /*0x400a9c*/
  v10 = std::ostream::operator<<(v9, buf); /*0x400aae*/
  std::ostream::operator<<(v10, &std::endl<char,std::char_traits<char>>); /*0x400abb*/
  std::operator<<<std::char_traits<char>>(&std::cout, "[*]Command:"); /*0x400aca*/
  if ( read(0, buf, 0x40u) > 4 ) /*0x400aee*/
    return 0; /*0x400b2f*/
  v11 = std::operator<<<std::char_traits<char>>(&std::cout, "[*]There are no commands...."); /*0x400afa*/
  std::ostream::operator<<(v11, &std::endl<char,std::char_traits<char>>); /*0x400b07*/
  v12 = std::operator<<<std::char_traits<char>>(&std::cout, "[*]Mission Failed...."); /*0x400b16*/
  std::ostream::operator<<(v12, &std::endl<char,std::char_traits<char>>); /*0x400b23*/
  return 0xFFFFFFFFLL; /*0x400b34*/
}