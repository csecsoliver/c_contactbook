#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ncurses.h>
#define INPUT_LENGTH 100
char *FILENAME = "contacts.csv";
typedef struct Contact {
    char name[INPUT_LENGTH];
    char address[INPUT_LENGTH];
    char email[INPUT_LENGTH];
    char number[INPUT_LENGTH];
};
struct citem {
    struct Contact contact;
    struct citem *next;
};
int add_new_entry();
struct citem* get_contacts();
void free_list(struct citem *head);
int print_contacts();
int main(int argc, char *argv[]) {
    if (argc >= 2) {
        FILENAME = argv[1];
    }

    while (true) {
        char input[INPUT_LENGTH];
        printf("Contact management\n1: List contacts\n2: add contact\n3. Help\nq: quit\n\nPlease enter your choice and press enter: ");
        fgets(input, INPUT_LENGTH, stdin);
        switch (input[0]) {
            case '1':
                print_contacts();
                break;
            case '2':
                add_new_entry();
                break;
            case '3':
                printf("When adding a contact, newlines and commas act as string terminators.\n"
                       "You can add a command line argument to chane the file the constact are save to and loaded from.\n");
                break;
            case 'q':
                return 0;
                break;
            default:
                printf("\nPlease enter a valid choice!\n");
                break;
        }
        printf("\n");
    }


    return 0;
}
int print_contacts() {
    struct citem *head = get_contacts();
    if (head == nullptr) {
        printf("No contacts found!\n");
        return -1;
    }
    struct citem *item = head;
    int counter = 0;
    while (true) {
        counter++;
        if (item->next == nullptr) {
            break;
        }
        printf("%d. %s\n", counter, item->contact.name);
        printf("   Address: %s\n", item->contact.address);
        printf("   Email: %s\n", item->contact.email);
        printf("   Phone: %s\n", item->contact.number);

        item = item->next;
    }
    free_list(head);
    return 0;
}
void rmstrchrs_lazy(char* target, const char* invalidChars) {
    for (int i = 0; invalidChars[i] != '\0'; i++) {
        while (true) {
            char* result = strchr(target, invalidChars[i]);
            if (result == nullptr) {
                break;
            }
            *result = '\0';
        }
    }
}
int add_new_entry() {
    FILE *fptr;
    fptr = fopen(FILENAME, "a");
    char name[INPUT_LENGTH];
    char address[INPUT_LENGTH];
    char email[INPUT_LENGTH];
    char number[INPUT_LENGTH];
    char invalidChars[] = ",\n";

    printf("Enter name: ");
    fgets(name, INPUT_LENGTH, stdin);
    rmstrchrs_lazy(name, invalidChars);
    printf("Enter address: ");
    fgets(address, INPUT_LENGTH, stdin);
    rmstrchrs_lazy(address, invalidChars);
    printf("Enter email: ");
    fgets(email, INPUT_LENGTH, stdin);
    rmstrchrs_lazy(email, invalidChars);
    printf("Enter number: ");
    fgets(number, INPUT_LENGTH, stdin);
    rmstrchrs_lazy(number, invalidChars);


    fprintf(fptr, "%s,%s,%s,%s\n", name, address, email, number);
    fclose(fptr);

    printf("\nSaved contact!\n\n");

    return 0;

}
struct citem* get_contacts() {
    struct citem *head;
    struct citem *temp;
    head = malloc(sizeof(struct citem));
    temp = head;
    FILE *fptr;
    fptr = fopen(FILENAME, "r");
    char buffer[5 * INPUT_LENGTH + 4];
    if (fptr == nullptr) {
        return nullptr;
    }
    char lastinput[INPUT_LENGTH];
    int counter = 0;
    while (fgets(buffer, 5 * INPUT_LENGTH + 4, fptr) != nullptr) {

        int j = 0;
        for (int i = 0; buffer[i] != '\0'; i++) {
            if (buffer[i] == ',' || buffer[i] == '\n') {
                lastinput[j] = '\0';
                switch (counter) {
                    case 0:
                        strcpy(temp->contact.name, lastinput);
                        break;
                    case 1:
                        strcpy(temp->contact.address, lastinput);
                        break;
                    case 2:
                        strcpy(temp->contact.email, lastinput);
                        break;
                    case 3:
                        strcpy(temp->contact.number, lastinput);
                        break;
                    default:
                        free_list(head);
                        return nullptr;
                }
                counter ++;
                j = 0;

            } else {
                lastinput[j] = buffer[i];
                j++;
            }
        }
        counter=0;
        temp->next = malloc(sizeof(struct citem));
        temp = temp->next;

    }
    return head;
}
void free_list(struct citem *head) {
    struct citem* nextitem = head;
    while (true) {
        struct citem* toclear = nextitem;
        nextitem = nextitem->next;
        free(toclear);
        if (nextitem == nullptr) {
            return;
        }
    }
}