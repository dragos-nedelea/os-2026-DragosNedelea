/*
 * syscalls.c - Direct POSIX file I/O using open(), write(), read(), and close().
 * Build: gcc -Wall -Wextra -o syscalls syscalls.c
 */
#include <fcntl.h>
#include <stdio.h>
#include <string.h>
#include <unistd.h>

static int write_payload(const char *path, const char *payload) {
    int fd = open(path, O_CREAT | O_WRONLY | O_TRUNC, 0644);
    if (fd < 0) {
        perror("open (write)");
        return -1;
    }
    printf("open returned descriptor %d\n", fd);

    ssize_t written = write(fd, payload, strlen(payload));
    if (written < 0) {
        perror("write");
        close(fd);
        return -1;
    }
    printf("write sent %zd bytes\n", written);
    close(fd);
    return 0;
}

static int read_payload(const char *path) {
    int fd = open(path, O_RDONLY);
    if (fd < 0) {
        perror("open (read)");
        return -1;
    }

    char buffer[64];
    ssize_t bytes_read = read(fd, buffer, sizeof(buffer) - 1);
    if (bytes_read < 0) {
        perror("read");
        close(fd);
        return -1;
    }
    buffer[bytes_read] = '\0';
    printf("read got %zd bytes: %s", bytes_read, buffer);
    close(fd);
    return 0;
}

int main(void) {
    const char *target_file = "note.txt";
    const char *text = "hello, kernel\n";

    if (write_payload(target_file, text) < 0)
        return 1;
    if (read_payload(target_file) < 0)
        return 1;

    return 0;
}
