#include <mqueue.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <errno.h>

#define MQ_NAME "/moja_vrsta"

// struktura sporočila
typedef struct {
    char ukaz;
    char vsebina[100];
} Sporocilo;

int main(int argc, char *argv[]) {
    if (argc < 2) {
        printf("Uporaba: %s [MSG <besedilo>] [CAS] [STOP]\n", argv[0]);
        return 1;
    }

    mqd_t mq = mq_open(MQ_NAME, O_WRONLY);
    if (mq == (mqd_t)-1) {
        perror("NAPAKA: Vrsta za sporocila ni na voljo");
        return 1;
    }

    for (int i = 1; i < argc; ++i) {
        Sporocilo sp;
        memset(&sp, 0, sizeof(Sporocilo));

        if (strcmp(argv[i], "MSG") == 0) {
            if (i + 1 >= argc) {
                printf("NAPAKA: MSG zahteva dodatno vsebino.\n");
                mq_close(mq);
                return 1;
            }
            if (strlen(argv[i + 1]) > 99) {
                printf("NAPAKA: Besedilo daljse od 99 znakov.\n");
                mq_close(mq);
                return 1;
            }
            sp.ukaz = 0x01;
            strncpy(sp.vsebina, argv[i + 1], 99);
            i++; // preskoci besedilo
        } else if (strcmp(argv[i], "CAS") == 0) {
            sp.ukaz = 0x02;
        } else if (strcmp(argv[i], "STOP") == 0) {
            sp.ukaz = 0x04;
        } else {
            printf("NAPAKA: Neznan ukaz '%s'.\n", argv[i]);
            continue;
        }

        if (mq_send(mq, (const char*)&sp, sizeof(Sporocilo), 0) == -1) {
            perror("NAPAKA: Neuspesno poslano sporocilo");
        }
    }

    mq_close(mq);
    return 0;
}