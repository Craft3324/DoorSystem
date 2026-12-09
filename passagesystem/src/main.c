#include "access.h"
#include "input.h"

#include <stdio.h>

static void print_menu(const AccessSystem *system)
{
    printf("\n========================================\n");
    printf("       ADMINISTRATION - PASSERSYSTEM\n");
    printf("========================================\n");
    printf("Statuslight: %-7s | Door: %s\n",
           access_lamp_name(system->lamp),
           system->door_open != 0 ? "OPEN" : "CLOSED");
    printf("1. Open door remotely\n");
    printf("2. List all cards\n");
    printf("3. Add a new card\n");
    printf("4. Update authorization for a card\n");
    printf("5. Simulate a card scan\n");
    printf("6. Exit\n");
    printf("----------------------------------------\n");
}

static void handle_add_card(AccessSystem *system)
{
    char card_number[CARD_NUMBER_LENGTH + 1];
    AddResult result;

    if (input_read_card_number(card_number, sizeof card_number) == 0) {
        return;
    }

    result = access_add_card(system, card_number);
    switch (result) {
    case ADD_OK:
        printf("Card %s has been registered. Authorization is NO by default.\n",
               card_number);
        break;
    case ADD_DUPLICATE:
        printf("Card number already registered.\n");
        break;
    case ADD_MEMORY_ERROR:
        printf("Error: Memory allocation failed. Card not added.\n");
        break;
    case ADD_DATE_ERROR:
        printf("Error: Current date could not be retrieved. Card not added.\n");
        break;
    case ADD_INVALID_NUMBER:
        printf("Error: Card number is invalid.\n");
        break;
    }
}

static void handle_update_authorization(AccessSystem *system)
{
    char card_number[CARD_NUMBER_LENGTH + 1];
    int authorized;

    if (input_read_card_number(card_number, sizeof card_number) == 0) {
        return;
    }

    if (input_read_int("Enter 1 to grant authorization, 0 to revoke: ",
                       0, 1, &authorized) == 0) {
        return;
    }

    if (access_update_authorization(system, card_number, authorized) != 0) {
        printf("Authorization for card %s has been updated to %s.\n",
               card_number, authorized != 0 ? "YES" : "NO");
    } else {
        printf("Card number is not registered.\n");
    }
}

static void handle_card_scan(AccessSystem *system)
{
    char card_number[CARD_NUMBER_LENGTH + 1];
    ScanResult result;

    if (input_read_card_number(card_number, sizeof card_number) == 0) {
        return;
    }

    result = access_scan_card(system, card_number);
    switch (result) {
    case SCAN_GRANTED:
        printf("AUTHORIZED CARD: Authorization granted. Door: OPEN. Light: GREEN.\n");
        break;
    case SCAN_DENIED:
        printf("REGISTERED CARD WITHOUT AUTHORIZATION: Authorization denied. Light: RED.\n");
        break;
    case SCAN_UNKNOWN:
        printf("UNKNOWN CARD: Card number is not registered. Authorization denied. ");
        printf("Light: RED.\n");
        break;
    }
}

int main(void)
{
    AccessSystem system;
    int choice;
    int running = 1;

    if (access_system_init(&system) == 0) {
        fprintf(stderr, "Could not allocate memory for card registry.\n");
        return 1;
    }

    while (running != 0) {
        print_menu(&system);

        if (input_read_int("Choose an option (1-6): ", 1, 6, &choice) == 0) {
            printf("\nInput terminated. Program exiting gracefully.\n");
            break;
        }

        switch (choice) {
        case 1:
            access_open_door_remotely(&system);
            break;
        case 2:
            access_list_cards(&system);
            break;
        case 3:
            handle_add_card(&system);
            break;
        case 4:
            handle_update_authorization(&system);
            break;
        case 5:
            handle_card_scan(&system);
            break;
        case 6:
            running = 0;
            printf("Program exiting.\n");
            break;
        default:
            // Should not be able to reach this since the menu validates the choice.
            printf("Invalid menu choice.\n");
            break;
        }
    }

    access_system_destroy(&system);
    return 0;
}
