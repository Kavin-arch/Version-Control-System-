#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "vcs.h"

#define INPUT_SIZE 1000

void display_menu() {
    printf("\n=== Version Control System Menu ===\n");
    printf("1. Save a new version\n");
    printf("2. Revert to a previous version\n");
    printf("3. Compare two versions (character & word differences)\n");
    printf("4. Display version history\n");
    printf("5. Edit current version\n");
    printf("6. Search for a keyword in versions\n");
    printf("7. Delete a version\n");
    printf("8. Exit\n");
    printf("Choose an option: ");
}

// Flush leftover characters from input buffer
void flush_input() {
    int c;
    while ((c = getchar()) != '\n' && c != EOF);
}

int main() {
    VersionControlSystem vcs;
    init_vcs(&vcs);

    int choice;
    char input[INPUT_SIZE];
    int version_id, version1, version2;

    printf("Welcome to Enhanced Version Control System!\n");

    do {
        display_menu();

        if (scanf("%d", &choice) != 1) {
            printf("Invalid input! Please enter a number.\n");
            flush_input();
            continue;
        }
        flush_input(); // remove leftover newline

        switch (choice) {
            case 1:
                printf("Enter document content: ");
                fgets(input, INPUT_SIZE, stdin);
                input[strcspn(input, "\n")] = 0;
                save_version(&vcs, input);
                break;

            case 2:
                printf("Enter version number to revert to: ");
                if (scanf("%d", &version_id) != 1) {
                    printf("Invalid input!\n");
                    flush_input();
                    break;
                }
                flush_input();
                revert_to_version(&vcs, version_id);
                break;

            case 3:
                printf("Enter first version number: ");
                if (scanf("%d", &version1) != 1) {
                    printf("Invalid input!\n");
                    flush_input();
                    break;
                }

                printf("Enter second version number: ");
                if (scanf("%d", &version2) != 1) {
                    printf("Invalid input!\n");
                    flush_input();
                    break;
                }
                flush_input();
                compare_versions(&vcs, version1, version2);
                break;

            case 4:
                display_version_history(&vcs);
                break;

            case 5:
                edit_current_version(&vcs);
                break;

            case 6:
                printf("Enter keyword to search: ");
                fgets(input, INPUT_SIZE, stdin);
                input[strcspn(input, "\n")] = 0;
                search_versions(&vcs, input);
                break;

            case 7:
                printf("Enter version number to delete: ");
                if (scanf("%d", &version_id) != 1) {
                    printf("Invalid input!\n");
                    flush_input();
                    break;
                }
                flush_input();
                delete_version(&vcs, version_id);
                break;

            case 8:
                printf("Goodbye! Cleaning up memory...\n");
                break;

            default:
                printf("Invalid option! Please try again.\n");
                break;
        }

    } while (choice != 8);

    free_vcs(&vcs);
    return 0;
}
