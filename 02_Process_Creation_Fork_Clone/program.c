#include <stdio.h>

int main(int argc, char *argv[]) {
    // argv[0] to zawsze nazwa programu
    // Prawdziwe argumenty zaczynają się od argv[1]
    
    if (argc > 1) {
        printf("PID: %d | Otrzymane dane: ", getpid());
        for (int i = 1; i < argc; i++) {
            printf("%s ", argv[i]);
        }
        printf("\n");
    } else {
        printf("PID: %d | Uruchomiono bez dodatkowych argumentow.\n", getpid());
    }
    
    return 0;
}