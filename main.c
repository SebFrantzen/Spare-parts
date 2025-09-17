#include <stdbool.h>
#include <stddef.h>
#include <stdio.h>
#include <string.h>

#define STR_SIZE 100

char response;
char wanted_part[STR_SIZE];

// Variable of whether the item was found
bool item_found = 0;

// Define inventory parts
const char parts[][STR_SIZE] = {"hydraulic pump", "PLC module", "servo motor"};

int main() {
  printf("Welcome to the spare part inventory!\n");

  while (item_found == 0) {

    printf("Which parts do you need?\n");

    printf("You can also write 'List parts' to see all available parts.\n");

    // User input
    fgets(wanted_part, STR_SIZE, stdin);
    // Remove the newline character if it's included by fgets
    wanted_part[strcspn(wanted_part, "\n")] = 0;

    // Check if the user input matches a part or "list parts"
    for (size_t i = 0; i < sizeof(parts) / STR_SIZE; ++i) {
      if (strcmp(wanted_part, parts[i]) == 0) {
        printf("You're in luck! We have %s in stock!\n", wanted_part);
        item_found = 1;
        break;
      } else if (strcmp(wanted_part, "List parts") == 0) {
        puts("Parts:");
        for (size_t i = 0; i < sizeof(parts) / STR_SIZE; ++i) {
          puts(parts[i]);
        }
        break;
      } else {
        printf("Sorry, we don't have %s in stock.\n", wanted_part);
        // Ask if they want something else
        printf("Would you like anything else? (y/n): ");
        scanf(" %c", &response);
      }

      if (response == 'y') {
        break; // If yes, continue the loop
      } else if (response == 'n') {
        printf("Goodbye!\n");
        return 0; // If no, end program.
      }
    }
  }

  return 0;
}