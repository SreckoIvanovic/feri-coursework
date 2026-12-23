#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <pthread.h>
#include <unistd.h>  // za read, close
#include <fcntl.h>   // za open

#define BUFFER_SIZE 64

// Globalne promenljive
int total_bytes_read = 0;
int active_threads = 0;

pthread_mutex_t bytes_mutex = PTHREAD_MUTEX_INITIALIZER;
pthread_mutex_t active_mutex = PTHREAD_MUTEX_INITIALIZER;
pthread_cond_t active_cond = PTHREAD_COND_INITIALIZER;

// Struktura za argumente niti
typedef struct {
    const char *filename;
} ThreadArg;

// Funkcija niti
void *reader_thread(void *arg) {
    ThreadArg *thread_arg = (ThreadArg *)arg;
    int fd = open(thread_arg->filename, O_RDONLY);

    if (fd == -1) {
        fprintf(stderr, "Napaka pri odpiranju datoteke %s\n", thread_arg->filename);
        goto cleanup;
    }

    char buffer[BUFFER_SIZE];
    ssize_t bytes;

    while ((bytes = read(fd, buffer, sizeof(buffer))) > 0) {
        fwrite(buffer, 1, bytes, stdout);
        fflush(stdout);

        pthread_mutex_lock(&bytes_mutex);
        total_bytes_read += bytes;
        pthread_mutex_unlock(&bytes_mutex);
    }

    close(fd);

cleanup:
    pthread_mutex_lock(&active_mutex);
    active_threads--;
    pthread_cond_signal(&active_cond);
    pthread_mutex_unlock(&active_mutex);

    free(thread_arg);
    return NULL;
}

// Glavna funkcija
int main(int argc, char *argv[]) {
    if (argc < 2) {
        fprintf(stderr, "Uporaba: %s vhod1 [vhod2 ... vhodN]\n", argv[0]);
        return EXIT_FAILURE;
    }

    for (int i = 1; i < argc; ++i) {
        pthread_t tid;
        ThreadArg *arg = malloc(sizeof(ThreadArg));
        if (!arg) {
            fprintf(stderr, "Napaka pri alokaciji pomnilnika\n");
            return EXIT_FAILURE;
        }

        arg->filename = argv[i];

        pthread_mutex_lock(&active_mutex);
        active_threads++;
        pthread_mutex_unlock(&active_mutex);

        if (pthread_create(&tid, NULL, reader_thread, arg) != 0) {
            fprintf(stderr, "Napaka pri zagonu niti za %s\n", argv[i]);
            free(arg);
            continue;
        }

        pthread_detach(tid);
    }

    // Cekanje da se sve niti zavrse
    pthread_mutex_lock(&active_mutex);
    while (active_threads > 0) {
        pthread_cond_wait(&active_cond, &active_mutex);
    }
    pthread_mutex_unlock(&active_mutex);

    fprintf(stderr, "stevilo prebranih zlogov: %d\n", total_bytes_read);
    return EXIT_SUCCESS;
}