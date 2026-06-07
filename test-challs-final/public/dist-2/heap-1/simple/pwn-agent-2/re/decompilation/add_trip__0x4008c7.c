void __cdecl add_trip()
{
  ssize_t v0; // rax
  char *v1; // rax
  ssize_t v2; // rax
  char *v3; // rax
  ssize_t v4; // rax
  char *v5; // rax
  ssize_t v6; // rax
  char *v7; // rax
  ssize_t v8; // rax
  char *v9; // rax
  int v10; // eax
  char choice[4]; // [rsp+0h] [rbp-10h] BYREF
  int choice_num; // [rsp+4h] [rbp-Ch]
  trip *newTrip; // [rsp+8h] [rbp-8h]

  if ( tIndex == 7 ) /*0x4008d8*/
  {
    puts("Cannot add more trips."); /*0x4008df*/
    exit(0); /*0x4008e9*/
  }
  puts("Adding new trips..."); /*0x4008f3*/
  newTrip = (trip *)malloc(0x10u); /*0x400902*/
  puts("Choose a Distance: ");
  puts("1. 0x80 "); /*0x400915*/
  puts("2. 0x110 "); /*0x40091f*/
  puts("3. 0x128 "); /*0x400929*/
  puts("4. 0x150 "); /*0x400933*/
  puts("5. 0x200 "); /*0x40093d*/
  printf("> "); /*0x40094c*/
  fgets(choice, 4, stdin); /*0x400964*/
  choice_num = atoi(choice); /*0x400975*/
  switch ( choice_num )
  {
    case 1:
      v0 = strtoul("0x80", 0, 0); /*0x40099e*/
      newTrip->distance = v0; /*0x4009aa*/
      v1 = (char *)malloc(newTrip->distance); /*0x4009b9*/
      newTrip->destination = v1; /*0x4009c5*/
      printf("Destination: ");
      fgets(newTrip->destination, newTrip->distance, stdin); /*0x4009f4*/
      goto LABEL_10; /*0x4009f9*/
    case 2:
      v2 = strtoul("0x110", 0, 0); /*0x400a0d*/
      newTrip->distance = v2; /*0x400a19*/
      v3 = (char *)malloc(newTrip->distance); /*0x400a28*/
      newTrip->destination = v3; /*0x400a34*/
      printf("Destination: ");
      fgets(newTrip->destination, newTrip->distance, stdin); /*0x400a63*/
      goto LABEL_10; /*0x400a68*/
    case 3:
      v4 = strtoul("0x128", 0, 0); /*0x400a7c*/
      newTrip->distance = v4; /*0x400a88*/
      v5 = (char *)malloc(newTrip->distance); /*0x400a97*/
      newTrip->destination = v5; /*0x400aa3*/
      printf("Destination: ");
      fgets(newTrip->destination, newTrip->distance, stdin); /*0x400ad2*/
      goto LABEL_10; /*0x400ad7*/
    case 4:
      v6 = strtoul("0x150", 0, 0); /*0x400aeb*/
      newTrip->distance = v6; /*0x400af7*/
      v7 = (char *)malloc(newTrip->distance); /*0x400b06*/
      newTrip->destination = v7; /*0x400b12*/
      printf("Destination: ");
      fgets(newTrip->destination, newTrip->distance, stdin); /*0x400b41*/
      goto LABEL_10; /*0x400b46*/
    case 5:
      v8 = strtoul("0x200", 0, 0); /*0x400b57*/
      newTrip->distance = v8; /*0x400b63*/
      v9 = (char *)malloc(newTrip->distance); /*0x400b72*/
      newTrip->destination = v9; /*0x400b7e*/
      printf("Destination: ");
      fgets(newTrip->destination, newTrip->distance, stdin); /*0x400bad*/
LABEL_10:
      printf("Trip %lu added.\n", (unsigned int)tIndex); /*0x400bc0*/
      v10 = tIndex++; /*0x400bd7*/
      trips[v10] = newTrip; /*0x400bec*/
      break; /*0x400bec*/
    default:
      puts("Can't you count?"); /*0x400bb9*/
      break; /*0x400bbe*/
  }
}