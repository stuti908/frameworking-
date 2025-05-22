#include <stdio.h>
#include <stdlib.h>
//#include <pthread.h>
#include <unistd.h>
#include <termios.h>
#include <stdint.h>
#include <sys/ioctl.h>
#include <linux/serial.h>
#include <fcntl.h>
#include <string.h>
#include <stddef.h>
#include "payload_frame.h"
#include "crc.h"

#define BAUD_RATE B115200

int uart_485() {
    int port = open("/dev/ttyLP2", O_RDWR | O_NOCTTY);
    if (port == -1) {
        perror("error opening port");
        return -1;
    } else {
        printf("port 485 opened successfully\n");
    }

    struct termios temp;
    tcgetattr(port, &temp);
    cfmakeraw(&temp);
    cfsetispeed(&temp, BAUD_RATE);
    cfsetospeed(&temp, BAUD_RATE);
    temp.c_cflag = BAUD_RATE | CS8 | CLOCAL | CREAD;
    tcsetattr(port, TCSANOW, &temp);

    return port;
}

int uart_232() {
    int port1 = open("/dev/ttyLP0", O_RDWR | O_NOCTTY);
    if (port1 == -1) {
        perror("error opening port");
        return -1;
    } else {
        printf("port 232 opened successfully\n");
    }

    struct termios temp;
    tcgetattr(port1, &temp);
    cfmakeraw(&temp);
    cfsetispeed(&temp, BAUD_RATE);
    cfsetospeed(&temp, BAUD_RATE);
    temp.c_cflag = BAUD_RATE | CS8 | CLOCAL | CREAD;
    tcsetattr(port1, TCSANOW, &temp);

    return port1;
}

void data_buffer() {
    int port = uart_485();
    int port1 = uart_232();
    uint8_t data_buffer[1024];
    size_t data_index = 0;
    uint8_t start_byte[3] = {0xFF, 0x50, 0x54};
    uint16_t payload_len = 0;
    int byte_count = 0;
    uint8_t payload_data[1024];
    uint16_t recv_crc, computed_crc;

    while (1) {
        uint8_t byte;
        int bytes = read(port, &byte, 1);

        if (bytes > 0) {
            printf("0x%02X\n", byte);
            switch (byte_count) {
                case 0:
                    if (byte == start_byte[0]) {
                        data_buffer[data_index++] = byte;
                        printf("got my first byte\n");
                        byte_count++;
                    }
                    break;

                case 1:
                    if (byte == start_byte[1]) {
                        data_buffer[data_index++] = byte;
                        printf("got my 2nd byte\n");
                        byte_count++;
                    } else {
                        byte_count = 0;
                        data_index = 0;
                    }
                    break;

                case 2:
                    if (byte == start_byte[2]) {
                        data_buffer[data_index++] = byte;
                        printf("got my 3rd byte\n");
                        byte_count++;
                    } else {
                        byte_count = 0;
                        data_index = 0;
                    }
                    break;

                case 3:
                    data_buffer[data_index++] = byte;
                    byte_count++;
                    break;

                case 4:
                    data_buffer[data_index++] = byte;
                    payload_len = data_buffer[3]| data_buffer[4];
                    printf("\nPayload (%d bytes):\n", payload_len);
                    byte_count++;
                    break;

                case 5:
                    data_buffer[data_index++] = byte;

                    if (data_index == (3 + 2 + payload_len)) {
                        memcpy(payload_data, &data_buffer[3], payload_len);

                        printf("here");

                        recv_crc = (data_buffer[data_index - 2] << 8) | data_buffer[data_index - 1];

                        computed_crc = crc16(payload_data, payload_len);

                        printf("\n recv_crc: 0x%04X, compute_crc: 0x%04X\n", recv_crc, computed_crc);


                        if (recv_crc == computed_crc) {

                            if (payload_frame(payload_data, payload_len) == 0)

                            {
                                printf("\n*\n");
                                write(port1, data_buffer, data_index);
                                printf("\n**\n");
                                for (int i = 0; i < data_index; i++) {
                                    printf("0x%02X ", data_buffer[i]);
                                }
                                printf("data sent \n");
                            }
                           else
                            {
                                printf("Frame not valid\n");
                               byte_count = 0;
                            data_index = 0;
                            }
                        }
                         else
                            {
                            printf("CRC mismatch, discard frame\n");
                            }

                        byte_count = 0;
                        data_index = 0;
                    }

                    break;
            }
        }
    }

}

int main() {
 /*   pthread_t dataset1;
    pthread_create(&dataset1, NULL, data_buffer, NULL);

    while (1) {
       ;
    }
*/
    data_buffer();
    return 0;
}
