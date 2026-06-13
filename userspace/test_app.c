#include <stdio.h>
#include <stdlib.h>
#include <fcntl.h>
#include <unistd.h>
#include <string.h>

#define DEVICE_PATH "/dev/CHAR_DEV"

int main() {
    int fd;
    char write_buf[] = "T:28.4C\n";
    char read_buf[256];

    printf("Opening device %s...\n", DEVICE_PATH);
    fd = open(DEVICE_PATH, O_RDWR);
    if (fd < 0) {
        perror("Failed to open the device. Did you run sudo insmod?");
        return 1;
    }

    // 1. Write the new temperature to the kernel
    printf("Writing to kernel: %s", write_buf);
    if (write(fd, write_buf, strlen(write_buf)) < 0) {
        perror("Failed to write to the device");
        close(fd);
        return 1;
    }

    // 2. Reset the file offset back to the start before reading
    lseek(fd, 0, SEEK_SET); 

    // 3. Read the data back from the kernel
    printf("Reading from kernel...\n");
    int bytes_read = read(fd, read_buf, sizeof(read_buf));
    
    if (bytes_read > 0) {
        read_buf[bytes_read] = '\0'; // Ensure it's a valid string
        printf("Success! Data read from kernel: %s", read_buf);
    } else {
        printf("Failed to read from the device.\n");
    }

    close(fd);
    return 0;
}