#ifndef ACCESS_H
#define ACCESS_H
#include <stddef.h>

#define CARD_NUMBER_LENGTH 20
#define CARD_DATE_LENGTH 10

typedef struct {
    char number[CARD_NUMBER_LENGTH + 1];
    int authorized;
    char added_date[CARD_DATE_LENGTH + 1];
} Card;

typedef enum {
    LAMP_OFF,
    LAMP_GREEN,
    LAMP_RED
} LampState;

typedef struct {
    Card *cards;
    size_t count;
    size_t capacity;
    LampState lamp;
    int door_open;
} AccessSystem;

typedef enum {
    ADD_OK,
    ADD_DUPLICATE,
    ADD_MEMORY_ERROR,
    ADD_DATE_ERROR,
    ADD_INVALID_NUMBER
} AddResult;

typedef enum {
    SCAN_GRANTED,
    SCAN_DENIED,
    SCAN_UNKNOWN
} ScanResult;

int access_system_init(AccessSystem *system);
void access_system_destroy(AccessSystem *system);
AddResult access_add_card(AccessSystem *system, const char *card_number);
void access_list_cards(const AccessSystem *system);
int access_update_authorization(AccessSystem *system,
                                const char *card_number,
                                int authorized);
ScanResult access_scan_card(AccessSystem *system, const char *card_number);
void access_open_door_remotely(AccessSystem *system);
const char *access_lamp_name(LampState lamp);

#endif
