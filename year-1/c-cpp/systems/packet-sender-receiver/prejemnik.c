#include <mqueue.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <errno.h>
#include <unistd.h>

#define MQ_NAME "/moja_vrsta"
#define MAX_MSG_SIZE 128
#define MAX_MSG_COUNT 10

// struktura sporočila
typedef struct {
    char ukaz;
    char vsebina[100];
} Sporocilo;

int main() {
    struct mq_attr attr;
    mqd_t mq;

    attr.mq_flags = 0;
    attr.mq_maxmsg = MAX_MSG_COUNT;
    attr.mq_msgsize = sizeof(Sporocilo);
    attr.mq_curmsgs = 0;

    // pokušaj kreiranja nove vrste
    mq = mq_open(MQ_NAME, O_CREAT | O_EXCL | O_RDONLY, 0644, &attr);
    if (mq == (mqd_t)-1) {
        perror("NAPAKA: Vrsta ze obstaja ali ni mogoce odpreti");
        return 1;
    }

    printf("KOMUNIKACIJSKI KANALI PRIPRAVLJENI\n");

    Sporocilo sp;
    ssize_t bytes_read;

    while (1) {
        bytes_read = mq_receive(mq, (char*)&sp, sizeof(Sporocilo), NULL);
        if (bytes_read >= 0) {
            switch (sp.ukaz) {
                case 0x01:
                    printf("prejeto sporocilo: \"%s\"\n", sp.vsebina);
                    break;
                case 0x02: {
                    time_t t = time(NULL);
                    printf("trenutni cas: %s", ctime(&t));
                    break;
                }
                case 0x04:
                    printf("PREJEMNIK SE ZAKLJUCUJE\n");
                    mq_close(mq);
                    mq_unlink(MQ_NAME);
                    return 0;
                default:
                    printf("NEZNAN UKAZ: %d\n", sp.ukaz);
            }
        } else {
            perror("Napaka pri branju sporočila");
        }
    }
}