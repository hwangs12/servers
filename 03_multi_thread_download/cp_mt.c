#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <fcntl.h>
#include <unistd.h>

#define NUM_THREADS 10

struct file_t {
    int src_fd;
    int dest_fd;
    long long int seg;
    long long int seg_til;
};

void* download(void* arg) {
    struct file_t* file1 = (struct file_t*) arg;
    char buf[4096] = {0};
    int num = 0;

    printf("%d, %d, %lld\n", file1->src_fd, file1->dest_fd, file1->seg);
    int src_fd = file1->src_fd;
    int dest_fd = file1->dest_fd;
    int seg = file1->seg;
    int n_read = 0;

    int count = 4096;
    off_t offset = file1->seg;
    off_t offset_last = file1->seg_til;
    /************************************************
    while ((num = pread(file_t->src_fd, buf, file_t->seg, 4096)) > 0) {
        pwrite(dest_fd, file_t->seg, num);
        file_t->seg += num;
    }
    ************************************************/
    while ((num = pread(src_fd, buf, count, offset)) > 0) {
        if (pwrite(dest_fd, buf, num, offset) < 0) {
            perror("failure to write");
            return NULL;
        }
        offset += num;
        if (offset > offset_last) {
            break;
        }
    }

    return NULL;   
};

int main(int argc, char *argv[]) {
    pthread_t threads[NUM_THREADS];
    struct file_t ft[NUM_THREADS];
    off_t fsize;
    int src_fd = open(argv[1], O_RDONLY, 0644);
    if (src_fd < 0) {
        perror("Error opening file");
        return 1;
    }
    fsize = lseek(src_fd, 0, SEEK_END);
    printf("The size of the file is %lld\n", fsize);
    size_t fchunk = fsize / 10;
    int dest_fd = open("output.txt", O_WRONLY | O_CREAT | O_TRUNC, 0644);
    if (dest_fd < 0) {
        perror("Error opening dest file");
        return 1;
    }

    for (int i = 0; i < NUM_THREADS; i++) {
        ft[i] = (struct file_t){.src_fd = src_fd, .dest_fd = dest_fd, .seg = fchunk*i, .seg_til = fchunk*(i+1)};
        if (i == 9) {
            ft[i].seg_til = fsize;
        }
    }
    // if 4000MB, i want 10 threads to take 400MB each
    for (int i = 0; i < NUM_THREADS; i++) {
        pthread_create(&threads[i], NULL, download, &ft[i]);
    }


    for (int i = 0; i < NUM_THREADS; i++) {
        void* return_val;
        if (pthread_join(threads[i], &return_val) != 0) {
            perror("Failed to join thread");
            return 1;
        }
    }

    close(src_fd);
    close(dest_fd);

}
