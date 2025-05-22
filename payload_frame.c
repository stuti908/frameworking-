#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <string.h>
#include"payload_frame.h"

int payload_frame( uint8_t *payload_data , size_t payload_len  )
{
    size_t payload_index = 0;
    uint8_t media;
    uint8_t src_len;
    uint8_t next_len;
    uint8_t des_len;

    payload_data[payload_index++] = 0x00;
    payload_data[payload_index++] = 0x00;

    media = payload_data[payload_index];
    printf("mute and unmute flag :%d\n", media);
    payload_index++;

    payload_data[payload_index] = 0x00;
    payload_index++;
    payload_data[payload_index] = 0x00;
    payload_index++;
    payload_data[payload_index] = 0x00;
    payload_index++;
    payload_data[payload_index] = 0x00;
    payload_index++;

    printf("we are here\n");

    src_len = payload_data[payload_index];
    payload_index++;

    payload_index += src_len;

    des_len = payload_data[payload_index];
    payload_index++;

    payload_index += des_len;
    next_len = payload_data[payload_index];
    payload_index++;

    payload_index += next_len;

    printf("finished\n");


    size_t expect_len = 2 + 1 + 4 + 1 + src_len + 1 + des_len + 1 + next_len;
     if(payload_len!= expect_len)
     {
        printf("frame size mismatch\n");
        payload_index = 0 ;
        return -1;
     }
     else
     {
      printf("got complete frame\n");
     }
     return 0;
}
/*




printf("des len %d\n", des_len);

                    for (int i = 0; i < des_len; i++)
                     {
                      printf("%c", payload_data[payload_index + i]);
                     }
                    printf("\n");


    */
