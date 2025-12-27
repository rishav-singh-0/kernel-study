#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <fcntl.h>
#include <errno.h>

#define DEVICE_PATH   "/dev/mychardev"
#define MAX_BUF_SIZE  256

/* Function prototypes */
static int open_device(const char *dev_path);
static ssize_t write_device(int fd, const char *buf, size_t len);
static ssize_t read_device(int fd, char *buf, size_t len);
static void print_buffer(const char *label, const char *buf, ssize_t len);
static void close_device(int fd);

/* Open the character device */
static int open_device(const char *dev_path)
{
    int fd = open(dev_path, O_RDWR);
    if (fd < 0) {
        perror("open");
        exit(EXIT_FAILURE);
    }

    printf("Device opened successfully: %s\n", dev_path);
    return fd;
}

/* Write data to the device */
static ssize_t write_device(int fd, const char *buf, size_t len)
{
    ssize_t ret = write(fd, buf, len);
    if (ret < 0) {
        perror("write");
        exit(EXIT_FAILURE);
    }

    printf("Written %zd bytes to device\n", ret);
    return ret;
}

/* Read data from the device */
static ssize_t read_device(int fd, char *buf, size_t len)
{
    ssize_t ret = read(fd, buf, len);
    if (ret < 0) {
        perror("read");
        exit(EXIT_FAILURE);
    }

    printf("Read %zd bytes from device\n", ret);
    return ret;
}

/* Print buffer contents safely */
static void print_buffer(const char *label, const char *buf, ssize_t len)
{
    printf("%s (%zd bytes): \"", label, len);

    for (ssize_t i = 0; i < len; i++) {
        if (buf[i] >= 32 && buf[i] <= 126)
            putchar(buf[i]);
        else
            printf("\\x%02x", (unsigned char)buf[i]);
    }

    printf("\"\n");
}

/* Close the device */
static void close_device(int fd)
{
    close(fd);
    printf("Device closed\n");
}

/* Main test flow */
int main(void)
{
    int fd;
    char read_buf[MAX_BUF_SIZE];
    const char write_buf[] = "Hello from user space!";

    /* Open device */
    fd = open_device(DEVICE_PATH);

    /* Write test */
    write_device(fd, write_buf, strlen(write_buf));

    /* Clear buffer before read */
    memset(read_buf, 0, sizeof(read_buf));

    /* Read test */
    ssize_t bytes_read = read_device(fd, read_buf, sizeof(read_buf));

    /* Print received data */
    print_buffer("Data read", read_buf, bytes_read);

    /* Close device */
    close_device(fd);

    return 0;
}
