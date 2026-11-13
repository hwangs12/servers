#include <stdio.h>
#include <fcntl.h>
#include <unistd.h>
#include <string.h>

#define BUFFER_SIZE 4096

int main(int argc, char *argv[]) {
    int src_fd = open(argv[1], O_RDONLY);
    if (src_fd == -1) {
        perror("Error opening source file");
        return 1;
    }

    char msg[100];
    sprintf(msg, "%s%s", argv[2], argv[1]);

    int dest_fd = open(msg, O_WRONLY | O_CREAT | O_TRUNC, 0644);
    if (dest_fd == -1) {
        perror("Error creating destination file");
        close(src_fd);
        return 1;
    }

    char buffer[BUFFER_SIZE];
    ssize_t bytes_read;
    ssize_t bytes_written;
    while ((bytes_read = read(src_fd, buffer, sizeof(buffer))) > 0) {
        char *ptr = buffer; 
        while (bytes_read > 0) {
            bytes_written = write(dest_fd, ptr, bytes_read);

            if (bytes_written == -1) {
                perror("Error writing to destination file");
                close(src_fd);
                close(dest_fd);
                return 1;
            }

            bytes_read -= bytes_written;
            ptr += bytes_written;
        }
    }

    if (bytes_read == -1) {
        perror("Error reading source file");
    } else {
        printf("File copied successfully!\n");
    }

    close(src_fd);
    close(dest_fd);

    return 0;
}
