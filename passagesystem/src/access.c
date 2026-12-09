#include "access.h"

#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <windows.h>

#define INITIAL_CAPACITY 4U

static int access_grow_array(AccessSystem *system)
{
    size_t new_capacity;
    Card *new_cards;

    if (system->capacity == 0U) {
        new_capacity = INITIAL_CAPACITY;
    } else {
        if (system->capacity > SIZE_MAX / 2U) {
            return 0;
        }
        new_capacity = system->capacity * 2U;
    }

    if (new_capacity > SIZE_MAX / sizeof *system->cards) {
        return 0;
    }

    new_cards = realloc(system->cards, new_capacity * sizeof *system->cards);
    if (new_cards == NULL) {
        /* Den gamla pekaren ar fortfarande giltig om realloc misslyckas. */
        return 0;
    }

    system->cards = new_cards;
    system->capacity = new_capacity;
    return 1;
}

static int get_current_date(char *date_buffer, size_t buffer_size)
{
    time_t current_time;
    struct tm *local_time;

    current_time = time(NULL);
    if (current_time == (time_t)-1) {
        return 0;
    }

    local_time = localtime(&current_time);
    if (local_time == NULL) {
        return 0;
    }

    return strftime(date_buffer, buffer_size, "%Y-%m-%d", local_time) > 0U;
}

static void wait_three_seconds(void)
{
    clock_t start_time;
    clock_t current_time;

    // clock() makes it so the wait works without OS-specific libraries. It's a simple but inefficient "busy-wait" and consumes CPU time.
    start_time = clock();
    if (start_time == (clock_t)-1) {
        return;
    }

    do {
        current_time = clock();
        if (current_time == (clock_t)-1) {
            return;
        }
    } while ((double)(current_time - start_time) /
             (double)CLOCKS_PER_SEC < 3.0);
}

int access_system_init(AccessSystem *system)
{
    if (system == NULL) {
        return 0;
    }

    system->cards = malloc(INITIAL_CAPACITY * sizeof *system->cards);
    if (system->cards == NULL) {
        system->count = 0U;
        system->capacity = 0U;
        system->lamp = LAMP_OFF;
        system->door_open = 0;
        return 0;
    }

    system->count = 0U;
    system->capacity = INITIAL_CAPACITY;
    system->lamp = LAMP_OFF;
    system->door_open = 0;
    return 1;
}

void access_system_destroy(AccessSystem *system)
{
    if (system != NULL) {
        free(system->cards);
        system->cards = NULL;
        system->count = 0U;
        system->capacity = 0U;
        system->lamp = LAMP_OFF;
        system->door_open = 0;
    }
}

AddResult access_add_card(AccessSystem *system, const char *card_number)
{
    size_t index;
    Card new_card;

    if (system == NULL || card_number == NULL || card_number[0] == '\0' ||
        strlen(card_number) > CARD_NUMBER_LENGTH) {
        return ADD_INVALID_NUMBER;
    }

    for (index = 0U; index < system->count; index++) {
        if (strcmp(system->cards[index].number, card_number) == 0) {
            return ADD_DUPLICATE;
        }
    }

    if (system->count == system->capacity && access_grow_array(system) == 0) {
        return ADD_MEMORY_ERROR;
    }

    if (get_current_date(new_card.added_date,
                         sizeof new_card.added_date) == 0) {
        return ADD_DATE_ERROR;
    }

    (void)snprintf(new_card.number, sizeof new_card.number, "%s", card_number);
    new_card.authorized = 0; /* new card has no authorization initially */

    system->cards[system->count] = new_card;
    system->count++;
    return ADD_OK;
}

void access_list_cards(const AccessSystem *system)
{
    size_t index;

    if (system == NULL || system->count == 0U) {
        printf("There are no registered cards.\n");
        return;
    }

    printf("\nRegistered cards:\n");
    printf("%-22s %-15s %s\n", "Card Number", "Authorization", "Registered");
    printf("------------------------------------------------------\n");

    for (index = 0U; index < system->count; index++) {
        printf("%-22s %-15s %s\n",
               system->cards[index].number,
               system->cards[index].authorized != 0 ? "Yes" : "No",
               system->cards[index].added_date);
    }
}

int access_update_authorization(AccessSystem *system,
                                const char *card_number,
                                int authorized)
{
    size_t index;

    if (system == NULL || card_number == NULL) {
        return 0;
    }

    for (index = 0U; index < system->count; index++) {
        if (strcmp(system->cards[index].number, card_number) == 0) {
            system->cards[index].authorized = authorized != 0;
            return 1;
        }
    }

    return 0;
}

ScanResult access_scan_card(AccessSystem *system, const char *card_number)
{
    size_t index;

    if (system == NULL || card_number == NULL) {
        return SCAN_UNKNOWN;
    }

    for (index = 0U; index < system->count; index++) {
        if (strcmp(system->cards[index].number, card_number) == 0) {
            if (system->cards[index].authorized != 0) {
                system->lamp = LAMP_GREEN;
                system->door_open = 1;
                return SCAN_GRANTED;
            }

            system->lamp = LAMP_RED;
            system->door_open = 0;
            return SCAN_DENIED;
        }
    }

    system->lamp = LAMP_RED;
    system->door_open = 0;
    return SCAN_UNKNOWN;
}

void access_open_door_remotely(AccessSystem *system)
{
    if (system == NULL) {
        return;
    }

    system->door_open = 1;
    system->lamp = LAMP_GREEN;
    printf("DOOR: OPEN | LAMP STATUS: GREEN\n");
    printf("Door opening is active for three seconds\n");

    wait_three_seconds();

    system->door_open = 0;
    system->lamp = LAMP_OFF;
    printf("DOOR: CLOSED | LAMP STATUS: OFF\n");
}

const char *access_lamp_name(LampState lamp)
{
    switch (lamp) {
    case LAMP_GREEN:
        return "GREEN";
    case LAMP_RED:
        return "RED";
    case LAMP_OFF:
    default:
        return "OFF";
    }
}
