#include <ctype.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#ifdef _WIN32
#define CLEAR_CMD "cls"
#else
#define CLEAR_CMD "clear"
#endif

#define INPUT_LENGTH 100

char *FILENAME = "contact_book_data.csv";

typedef struct Contact
{
    char name[INPUT_LENGTH];
    char address[INPUT_LENGTH];
    char email[INPUT_LENGTH];
    char number[INPUT_LENGTH];
} Contact;

Contact contact_array[100];

int add_new_entry();
int list_contacts();
void print_contact(const Contact *contact);
int read_from_csv(Contact contact_array[]);
void search_contacts();
void clear_terminal();

void print_help() {
    printf("Commands listed below:\n");
    printf("  add    - Add new contact\n");
    printf("  list   - List all contacts\n");
    printf("  search - Search for a contact\n");
    printf("  clear  - Clear the terminal\n");
    printf("  help   - Help menu that lists all these commands\n");
    printf("  quit   - Quit action\n");
}

int main() {
    char command[INPUT_LENGTH];

    print_help();

    while (1) {
        printf("\nEnter command: ");
        if (fgets(command, sizeof(command), stdin) == NULL) break;
        
        command[strcspn(command, "\n")] = '\0'; 

        if (strcmp(command, "add") == 0) {
            add_new_entry();
        } else if (strcmp(command, "list") == 0) {
            list_contacts();
        } else if (strcmp(command, "search") == 0) {
            search_contacts();
        } else if (strcmp(command, "clear") == 0) {
            clear_terminal();
        } else if (strcmp(command, "help") == 0) {
            print_help();
        } else if (strcmp(command, "quit") == 0) {
            return 0;
        } else {
            printf("'%s' is not a known command.\n", command);
        }
    }

    return 0;
}

void clear_terminal() {
    system(CLEAR_CMD);
}

int add_new_entry() {
    FILE *fptr;

    fptr = fopen(FILENAME, "a");
    if (fptr == NULL) {
        printf("Could not open %s\n", FILENAME);
        return 1;
    }

    char name[INPUT_LENGTH];
    char address[INPUT_LENGTH];
    char email[INPUT_LENGTH];
    char number[INPUT_LENGTH];

    printf("Enter name: ");
    fgets(name, INPUT_LENGTH, stdin);
    name[strcspn(name, "\n")] = '\0';

    printf("Enter address: ");
    fgets(address, INPUT_LENGTH, stdin);
    address[strcspn(address, "\n")] = '\0';

    printf("Enter email: ");
    fgets(email, INPUT_LENGTH, stdin);
    email[strcspn(email, "\n")] = '\0';

    printf("Enter number: ");
    fgets(number, INPUT_LENGTH, stdin);
    number[strcspn(number, "\n")] = '\0';

    fprintf(fptr, "\n\"%s\",\"%s\",\"%s\",\"%s\"", name, address, email, number);
    fclose(fptr);

    printf("\nSaved contact!\n");

    return 0;
}

int list_contacts() {
    int contact_count = read_from_csv(contact_array);

    for (int i = 0; i < contact_count; i++) { 
        print_contact(&contact_array[i]); 
    }  

    return 0; 
}

void print_contact(const Contact *contact) {
    printf("Name: %s\n", contact->name);
    printf("Address: %s\n", contact->address);
    printf("Email: %s\n", contact->email);
    printf("Number: %s\n", contact->number);
    printf("\n");
}

int read_from_csv(Contact contact_array[]) {
    FILE *fptr;
    char buffer[(INPUT_LENGTH * 4 + 5)];
    int i = 0;

    fptr = fopen(FILENAME, "r");
    if (fptr == NULL) {
        printf("Could not open %s\n", FILENAME);
        return 0;
    }

    while (fgets(buffer, sizeof(buffer), fptr)) {
        char *p = buffer;
        while (*p == ' ' || *p == '\t' || *p == '\r' || *p == '\n') p++;
        if (*p == '\0') continue;

        char *new_line_pointer = strchr(buffer, '\n');
        if (new_line_pointer) *new_line_pointer = '\0';

        int in_quotes = 0;
        char *field_start = p;
        int x = 0;

        for (; *p; p++) {
            if (*p == '"') {
                in_quotes = !in_quotes;
            } else if (*p == ',' && !in_quotes) {
                *p = '\0';

                char *clean_field = field_start;
                if (clean_field[0] == '"') clean_field++;
                int len = strlen(clean_field);
                if (len > 0 && clean_field[len - 1] == '"') clean_field[len - 1] = '\0';

                if (x == 0) {
                    strncpy(contact_array[i].name, clean_field, INPUT_LENGTH - 1);
                    contact_array[i].name[INPUT_LENGTH - 1] = '\0';
                } else if (x == 1) {
                    strncpy(contact_array[i].address, clean_field, INPUT_LENGTH - 1);
                    contact_array[i].address[INPUT_LENGTH - 1] = '\0';
                } else if (x == 2) {
                    strncpy(contact_array[i].email, clean_field, INPUT_LENGTH - 1);
                    contact_array[i].email[INPUT_LENGTH - 1] = '\0';
                }
                x++;
                field_start = p + 1;
            }
        }

        char *clean_field = field_start;
        if (clean_field[0] == '"') clean_field++;
        int len = strlen(clean_field);
        if (len > 0 && clean_field[len - 1] == '"') clean_field[len - 1] = '\0';

        if (x == 3) {
            strncpy(contact_array[i].number, clean_field, INPUT_LENGTH - 1);
            contact_array[i].number[INPUT_LENGTH - 1] = '\0';
        }

        i++;
        if (i >= 100) break;
    }

    fclose(fptr);
    return i;
}

void search_contacts() {
    char term[INPUT_LENGTH];
    printf("Enter search term: ");
    if (fgets(term, sizeof(term), stdin) == NULL) return;
    term[strcspn(term, "\n")] = '\0';

    int contact_count = read_from_csv(contact_array);
    int found = 0;

    for (int i = 0; i < contact_count; i++) {
        if (strstr(contact_array[i].name, term) ||
            strstr(contact_array[i].address, term) ||
            strstr(contact_array[i].email, term) ||
            strstr(contact_array[i].number, term)) {
            print_contact(&contact_array[i]);
            found++;
        }
    }

    if (found == 0) {
        printf("No contacts found matching '%s'.\n", term);
    } else {
        printf("Found %d contact(s).\n", found);
    }
}