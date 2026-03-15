#include <stdio.h>
#include <fcntl.h>
#include <unistd.h>
#include <sys/ioctl.h>
#include <stdint.h>

#define LED_ON  _IOW('a','a',int32_t*)
#define LED_OFF _IOW('a','b',int32_t*)

int main()
{
    int fd = open("/dev/gpio_led", O_RDWR);

    if(fd < 0)
    {
        perror("Failed to open device");
        return -1;
    }

    ioctl(fd, LED_ON, 0);
    printf("LED ON\n");

    sleep(1);

    ioctl(fd, LED_OFF, 0);
    printf("LED OFF\n");

    char buf[2];

    read(fd, buf, 2);

    printf("LED Status: %c\n", buf[0]);

    close(fd);

    return 0;
}