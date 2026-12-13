//Gives the program tools for displaying messages on the screen and reading what the user types.
#include <stdio.h>
//Gives the program tools for managing memory, ending the program and other general tasks.
#include <stdlib.h>
//Gives the program tools for working with words and text, such as copying and comparing them.
#include <string.h>
//Allows us to use true and false instead of only using numbers like 1 and 0.
#include <stdbool.h>
//Sets the maximum space reserved for a name or other word to 30 characters, including the ending marker.
#define MAX_WORD 30
//Gives the number 0 the name OK, meaning an operation worked successfully.
#define OK 0
//Gives -1 the name ERR_NOT_FOUND, meaning the requested customer or vehicle could not be found.
#define ERR_NOT_FOUND -1
//Gives -2 the name ERR_INVALID, meaning the information entered or provided is not valid.
#define ERR_INVALID -2
//Gives -3 the name ERR_UNAVAILABLE, meaning the requested vehicle cannot be used.
#define ERR_UNAVAILABLE -3
//Gives -4 the name ERR_MEMORY, meaning the computer could not provide the memory the program requested.
#define ERR_MEMORY -4
//Gives -5 the name ERR_FILE, meaning something went wrong when opening, reading or saving a file.
#define ERR_FILE -5
//Sets the initial storage capacity for a new customer or vehicle to 4 memory spaces.
#define START_CAPACITY 4
//Reserves space for a vehicle number plate, with room for up to 9 characters and the ending marker.
#define MAX_PLATE 10
//Makes sure a bank card number  contains 16 digits.
#define CARD_DIGITS 16
//Sets 1990 as the earliest vehicle or date year accepted by the program.
#define MIN_YEAR 1990
//Sets 2026 as the latest vehicle year accepted by the program.
#define CURRENT_YEAR 2026
//Sets the lowest allowed vehicle rental price per day to 10.
#define MIN_PRICE 10.0f
//Sets the highest allowed vehicle rental price per day to 1000.
#define MAX_PRICE 1000.0f
//Sets the maximum rental period to 30 days.
#define MAX_RENTAL_DAYS 30
//Sets a multiplier of 1.5 for calculating a late fee when that calculation is used.
#define LATE_FEE_FACTOR 1.5f
//Gives the vehicle information file the name vehicles.txt.
#define VEHICLES_FILE "vehicles.txt"
//Gives the customer information file the name customers.txt.
#define CUSTOMERS_FILE "customers.txt"
//Gives the rental information file the name rentals.txt.
#define RENTALS_FILE "rentals.txt"

//STRUCTURES:
//CUSTOMER STRUCTURE:
//Starts creating a new information form that will describe a customer.
typedef struct {
    int id;
    char first_name[MAX_WORD];
    char last_name[MAX_WORD];
} Customer;

//VEHICLE STRUCTURE:
//Creates an information form for a vehicle.
typedef struct {
    int id;
    char brand[MAX_WORD];
    char model[MAX_WORD];
    char plate[MAX_PLATE];
    char category;
    int year;
    float price_per_day;
    bool available;
} Vehicle;

//DATE STRUCTURE:
//Starts creating a form for storing a calendar date.
typedef struct {
    int day;
    int month;
    int year;
} Date;

//PAYMENT DETAILS UNION:
//Creates a shared storage space for different kinds of payment information.
typedef union {
    char card_number[CARD_DIGITS + 1];
    float cash_given;
} PaymentDetails;

//PAYMENT STRUCTURE.
//Creates a complete payment information form.
typedef struct {
    char method;
    PaymentDetails details;
} Payment;

//RENTAL STRUCTURE:
//Creates an information form for one vehicle rental and gives the structure the name Rental.
typedef struct Rental {
    int id;
    int vehicle_id;
    int customer_id;
    Date start;
    int days;
    bool insurance;
    float total_cost;
    Payment payment;
    bool active;
    struct Rental *next;
} Rental;

//OUR FUNCTION DECLARATIONS (PROTOTYPES):
//Creates a function that adds a new customer to the customer list and returns the address of the updated list.
Customer *add_customer(Customer *list, int *count);

//Creates a function that searches for a customer using their ID and returns the address of that customer if found.
Customer *find_customer_by_id(Customer *list, int count, int id);

//Creates a function that displays one customer's information; void means it does not return a result.
void print_customer(const Customer *c);

//Creates a function that displays all customers in the list.
void list_customers(const Customer *customers, int count);

//Creates a function that displays the customer menu and returns the option selected by the user.
int show_customer_menu(void);

//Creates a function that receives an error code and returns the matching error message as text.
const char *error_message(int code);

//Creates a function that checks whether the customer storage has enough room and increases it when necessary.
Customer *customer_array_capacity(Customer *list, int count, int *capacity);

//Creates a function that reads customer information from a file and returns the loaded customer list.
Customer *load_customers(const char *filename, int *count);

//Creates a function that reads vehicle information from a file and returns the loaded vehicle list.
Vehicle *load_vehicles(const char *filename, int *count);

//Creates a function that reads rental information from a file and returns the first rental in the linked list.
Rental *load_rentals(const char *filename);

//Creates a function that checks whether a date is valid and returns true or false.
bool valid_date(Date date);

//Creates a function that releases the memory used by all rentals in the linked list.
void free_rentals(Rental *head);

//Creates a function that saves vehicles, customers and rentals into their files and returns a success or error code.
int save_all(const Vehicle *fleet, int vc, const Customer *cust, int cc, const Rental *head);

//Creates a function that displays the main menu and returns the option selected by the user.
int show_main_menu(const Vehicle *fleet, int count);

//Vehicle menu functions
int show_vehicle_menu(void);
Vehicle *add_vehicle(Vehicle *fleet, int *count);
Vehicle *find_vehicle_by_id(Vehicle *fleet, int count, int id);
void print_vehicle(const Vehicle *v);
void list_vehicles(const Vehicle *fleet, int count, bool only_available);
int update_price(Vehicle *fleet, int count, int id);
int remove_vehicle(Vehicle *fleet, int *count, int id);
void sort_by_price(Vehicle *fleet, int count);

//Rental menu function
Rental *run_rental_menu(Vehicle *fleet, int vehicle_count,Customer *customers, int customer_count,Rental *head);


/* Additional vehicle and rental function prototypes. */
void clear_buffer(void);
const char *category_name(char category);
void swap_vehicles(Vehicle *a, Vehicle *b);
int show_rental_menu(void);
int days_in_month(int month, int year);
Rental *add_rental(Rental *head, Rental data);
Rental *find_active_rental(Rental *head, int vehicle_id);
float calculate_rental_cost(const Vehicle *v, int days, bool insurance);
int process_payment(Payment *p, float amount_due);
float calculate_late_fee(const Vehicle *v, int booked, int actual);
Rental *rent_vehicle(Vehicle *fleet, int vehicle_count, Customer *customers, int customer_count, Rental *head);
int return_vehicle(Vehicle *fleet, int vehicle_count, Rental *head);
float insurance_per_day(char category);
void print_active_rentals(const Rental *head, const Vehicle *fleet, int vc, const Customer *customers, int cc);

//This is where the program begins running; int means it will return a whole number when it finishes.
int main(void) {
    /* ------------------------------------------------------------
     * Team members:
     * 1. Miriam Ezookwa Quaisie, Student ID:100011213
     *    Responsible for:Vehicle management (V1-V7).
     * 2. Jochebed Ezookwa Quaisie, Student ID:100011137
     *    Responsible for: Customer management (C1-C3), saving/loading, main program.
     * 3. Denis Maingi Mutunga, Student ID: 100011920
     *    Responsible for: R1-R5, T1-T5,returning and payment.
     * ------------------------------------------------------------ */
//Creates a pointer for the customer list; NULL means we have not loaded or stored any customers in it yet
    Customer *customers = NULL;
//Creates a pointer for the vehicle list; NULL means no vehicle list is connected yet.
    Vehicle *fleet = NULL;
//Creates a pointer for the rental linked list; NULL means there are no rentals connected yet.
    Rental *rentals = NULL;

    int customer_count = 0;//Creates a counter and starts it at zero because no customers have been loaded yet.
    int vehicle_count = 0;//Creates a counter and starts it at zero because no vehicles have been loaded yet.
    int customer_capacity = START_CAPACITY;//Sets the initial customer storage size to 4 spaces.

//Opens the customer file, loads its records and updates customer_count with how many were loaded.
    customers = load_customers(CUSTOMERS_FILE, &customer_count);
//Opens the vehicle file, loads its records and updates vehicle_count with how many were loaded.
    fleet = load_vehicles(VEHICLES_FILE, &vehicle_count);
//Creates space for vehicles if none were loaded,it exits safely if memory allocation fails.
    if (fleet == NULL) {
        fleet = malloc(START_CAPACITY * sizeof(Vehicle));
        if (fleet == NULL) {
            printf("Sorry, your vehicle memory allocation failed.\n");
            free(customers);
            free_rentals(rentals);
            return 1;
        }
    }
//Opens the rental file and loads its records into a linked list.
    rentals = load_rentals(RENTALS_FILE);

//Checks whether the number of loaded customers is greater than 4.
    customer_capacity = customer_count > START_CAPACITY
//The question mark ? and : is a shorter way of writing an if/else decision.
//THEREFOR:If CUSTOMER_COUNT is greater THAN 4, use the customer count; otherwise, use 4 as the storage capacity.
                        ? customer_count : START_CAPACITY;
//Creates a variable that will hold the number the user selects from the main menu.
    int choice;
//Starts a loop that will keep showing the main menu until the user chooses to exit.
       do {
        choice = show_main_menu(fleet, vehicle_count);
        switch (choice) {//Checks the user's choice and decides which section of the program should run.

            case 1: {//Opens the vehicle management menu and handles the selected vehicle operation.
                int vehicle_choice;
                do {
                    vehicle_choice = show_vehicle_menu();
                    switch (vehicle_choice) {
                        case 1: {
                            Vehicle *temp = add_vehicle(fleet, &vehicle_count);
                            if (temp != NULL) {
                                fleet = temp;
                            }
                            break;
                        }
                        case 2:
                            list_vehicles(fleet, vehicle_count, false);
                            break;
                        case 3:
                            list_vehicles(fleet, vehicle_count, true);
                            break;
                        case 4: {
                            int id;
                            printf("Enter vehicle ID: ");
                            if (scanf("%d", &id) == 1) {
                                Vehicle *found =
                                    find_vehicle_by_id(fleet, vehicle_count, id);
                                if (found != NULL) {
                                    print_vehicle(found);
                                } else {
                                    printf("Vehicle not found.\n");
                                }
                            } else {
                                printf("Invalid ID.\n");
                            }
                            break;
                        }
                        case 5: {
                            int id;
                            printf("Enter vehicle ID: ");
                            if (scanf("%d", &id) == 1) {
                                update_price(fleet, vehicle_count, id);
                            } else {
                                printf("Invalid ID.\n");
                            }
                            break;
                        }
                        case 6: {
                            int id;
                            printf("Enter vehicle ID: ");
                            if (scanf("%d", &id) == 1) {
                                remove_vehicle(fleet, &vehicle_count, id);
                            } else {
                                printf("Invalid ID.\n");
                            }
                            break;
                        }
                        case 7:
                            sort_by_price(fleet, vehicle_count);
                            break;
                        case 0:
                            break;
                        default:
                            printf("Invalid choice.\n");
                    }
                } while (vehicle_choice != 0);
                break;
            }

            case 2: {//Handles customer registration, listing and searching through the customer menu.
                int customer_choice;
                do {
                    customer_choice = show_customer_menu();
                    switch (customer_choice) {
                        case 1: {
                            Customer *temp = customer_array_capacity(
                                customers, customer_count, &customer_capacity);
                            if (temp == NULL) {
                                printf("%s\n", error_message(ERR_MEMORY));
                                break;
                            }
                            customers = temp;
                            customers = add_customer(customers, &customer_count);
                            break;
                        }
                        case 2:
                            list_customers(customers, customer_count);
                            break;
                        case 3: {
                            int id;
                            printf("Kindly enter your customer ID: ");
                            if (scanf("%d", &id) != 1) {
                                printf("Invalid ID.\n");
                                int ch;
//Clears any remaining input until the user presses Enter or the input ends.
                                while ((ch = getchar()) != '\n' && ch != EOF);
                                break;
                            }
                            Customer *found = find_customer_by_id(
                                customers, customer_count, id);
                            if (found != NULL) {
                                print_customer(found);
                            } else {
                                printf("Sorry,customer not found.\n");
                            }
                            break;
                        }
                        case 0:
                            break;
                        default:
                            printf("Invalid choice. Kindly try again.\n");
                    }
                } while (customer_choice != 0);
                break;
            }
//Opens the rental menu and handles vehicle rental and return operations:
            case 3:
                rentals = run_rental_menu(
                    fleet, vehicle_count, customers, customer_count, rentals);
                break;
//Saves all vehicle, customer and rental information to their files.
            case 4: {
                int result = save_all(
                    fleet, vehicle_count,
                    customers, customer_count, rentals);
                printf("%s\n", error_message(result));//Tells whether saving was successful or if an error occurred.
                break;
            }
//Frees the current data and reloads vehicles, customers and rentals from their files.
             case 5: {
                int new_customer_count = 0;
                int new_vehicle_count = 0;
                Customer *new_customers = load_customers(CUSTOMERS_FILE, &new_customer_count);
                Vehicle *new_fleet = load_vehicles(VEHICLES_FILE, &new_vehicle_count);
                Rental *new_rentals = load_rentals(RENTALS_FILE);
                if (new_customers == NULL && new_customer_count > 0) {
                    free(new_fleet);
                    free_rentals(new_rentals);
                    printf("Sorry, your customer loading failed.\n Your existing data has been kept.\n");
                    break;
                }
                if (new_fleet == NULL && new_vehicle_count > 0) {
                    free(new_customers);
                    free_rentals(new_rentals);
                    printf("Sorry, your vehicle loading failed.\n Your existing data has been kept.\n");
                    break;
                }
                free(customers);
                free(fleet);
                free_rentals(rentals);
                customers = new_customers;
                fleet = new_fleet;
                rentals = new_rentals;
                customer_count = new_customer_count;
                vehicle_count = new_vehicle_count;
                customer_capacity = customer_count > START_CAPACITY
                                    ? customer_count : START_CAPACITY;
                printf("Your reload attempt is completed. Kindly check  for any messages.\n");
                break;
            }

//Runs this section when the user chooses to exit the main menu.
            case 0: {
                char answer;//Creates a character variable to store the user's y or n answer.

                do {//Keeps asking until the user enters y or n.
                    printf("Would you want to save changes before exiting? (y/n): ");
                    if (scanf(" %c", &answer) != 1) {
                        answer = 'n'; // Uses n if the input cannot be read.
                        break;
                    }
                    if (answer != 'y' && answer != 'Y' &&
                        answer != 'n' && answer != 'N') {
                        printf("Kindly enter y or n.Thank you\n");
                    }
                } while (answer != 'y' && answer != 'Y' &&
                         answer != 'n' && answer != 'N');
                if (answer == 'y' || answer == 'Y') { // Saves the data if the user agrees.
                    int result = save_all(
                        fleet, vehicle_count, customers, customer_count, rentals);
                    printf("%s\n", error_message(result)); // Displays the saving result.
                }
                break;
            }
            default: // Displays an error message if the user selects an unavailable menu option.
                if (choice != -1) {
                    printf("Invalid choice. Kindly try again.\n");
                }
        }//Ends the main menu switch statement.
//Keeps showing the main menu until the user chooses 0.
    } while (choice != 0);
    free(customers); // Frees the customer memory.
    free(fleet); // Frees the vehicle memory.
    free_rentals(rentals); // Frees all rental records.
    return 0; // Ends the program successfully.
} // Ends the main function.



//FUNCTIONS:
//Creates a function that searches the customer list for a particular ID and returns a pointer to the customer if found.
Customer *find_customer_by_id(Customer *list, int count, int id) {
    if (list == NULL || count <= 0){// Checks whether there is no customer list or whether the number of customers is zero or negative.
        return NULL; // Returns NULL because there is nobody to search through.
    }//Ends the initial safety check.

//Starts at the first customer and checks each customer until the end of the list.
    for (int i =0;i<count;i++){
//Checks whether the ID belonging to the current customer matches the ID we are searching for.
        if (list[i].id==id){
            return &list[i];// Returns the address of the matching customer so another function can use their information.
    }//Ends the ID comparison.
}//Ends the search loop after all customers have been checked.
    return NULL;//Returns NULL if the search finishes without finding the requested customer.
}//Ends the find_customer_by_id function.


//Creates a function that adds a new customer to the list and returns the customer list.
Customer *add_customer(Customer *list, int *count) {
//Checks that the counter exists, is not negative and that a non-empty list has valid storage.
    if (count == NULL || *count < 0 || (*count > 0 && list == NULL)) {
        return NULL;//Stops the operation if the customer information or counter is not usable.
    }// Ends the safety check.

    int new_id=1;//Starts the new customer's ID at 1 in case there are no existing customers.
    for (int i = 0; i < *count; i++) {//Goes through every customer already in the list.
//Checks whether the current customer's ID is equal to or greater than the next ID we planned to use.
        if (list[i].id >= new_id) {
            new_id = list[i].id + 1;// Sets the next ID to one higher than the current customer's ID.
        }//Ends the ID comparison.
    }//Ends the loop that works out the next available ID.
    char first_name[MAX_WORD];//Creates a temporary space to hold the new customer's first name.
    char last_name[MAX_WORD];//Creates a temporary space to hold the new customer's last name.
    printf("Enter first name: ");//Asks the user to enter the customer's first name.
    //Reads the first name, allowing up to 29 characters; the remaining space is for the ending marker.
    if (scanf("%29s", first_name) != 1) {
        return list;//Leaves the customer list unchanged if the first name could not be read.
    }//Ends the first-name input check.

    printf("Enter last name: ");//Asks the user to enter the customer's last name.
    if (scanf("%29s", last_name) != 1) {//Reads the last name, allowing up to 29 characters; the remaining space is for the ending marker.
        return list;//Leaves the customer list unchanged if the last name could not be read.
    }//Ends the last-name input check.

//Checks whether every character in the first name is an English letter.
    if (strspn(first_name, "ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz") != strlen(first_name) ||
//Checks whether every character in the last name is an English letter.
       strspn(last_name, "ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz") != strlen(last_name)) {
// Tells the user that names cannot contain numbers, spaces or symbols.
        printf("Sorry, names must contain letters only.\n");
        return list;//Stops registration and returns the original customer list without adding anyone.
       }//Ends the name validation check.

    list[*count].id = new_id;//Places the newly calculated ID into the next empty customer position.
    strcpy(list[*count].first_name, first_name);//Copies the first name entered by the user into the customer's record.
    strcpy(list[*count].last_name, last_name);//Copies the last name entered by the user into the customer's record.
    (*count)++; //Increases the customer count by one because a customer has been added.
    //Confirms that the customer was added and displays their new ID.
    printf("Customer information have been added.Customer ID: %d\n Thank you.\n ",new_id);
    return list;//Returns the customer list after the new customer has been added.
} //Ends the add_customer function.


void print_customer(const Customer *c) {//Creates a function that displays one customer's details without changing them.
    if (c == NULL) {//Checks whether the customer pointer does not point to a real customer.
        return;//Stops the function because there is no customer information to display.
    }//Ends the safety check.
    printf("%-8d %-20s %-20s\n",//Sets up three columns: an ID column, a first-name column and a last-name column.
           c->id, c->first_name, c->last_name);//Supplies the customer's ID, first name and last name to fill those columns.
} //Ends the print_customer function.

//Creates a function that displays all customer records without changing them.
void list_customers(const Customer *customers, int count){
    if (customers == NULL || count <= 0) {//Checks whether the customer list is missing or whether there are no customers to display.
        printf("Sorry, no customers have been registered yet.\n");//Tells the user that the customer list is empty.
        return;//Stops the function because there is nothing to display.
    }//Ends the empty-list check.

    printf("\n%-8s %-20s %-20s\n", "ID", "First Name", "Last Name");//Prints the three column headings with spaces to keep the table aligned.
    printf("---------------------------------------------------\n");//Prints a line to separate the headings from the customer records.

    for (int i =0; i <count; i++) {//Starts at the first customer and repeats until every customer has been displayed.
        printf("%-8d %-20s %-20s\n",customers[i].id,customers[i].first_name,customers[i].last_name);//Prints the current customer's ID, first name and last name in the table.
    }//Ends the loop after all customers have been printed.

    printf("----------------End of customer list.-------------------\n"); // Prints a message showing that the customer list has finished.
}//Ends the list_customers function.

//Creates a function that displays the customer menu and returns the user's selected number.
int show_customer_menu(void) {
    int choice;//Creates a variable to store the menu option entered by the user.

    printf("\n---CUSTOMER MANAGEMENT---\n");//Displays the title of the customer management section.
    printf("1. Register a customer\n");//Displays option 1 for registering a new customer.
    printf("2. List all customers\n");//Displays option 2 for viewing all registered customers.
    printf("3. Find customer by ID\n");//Displays option 3 for searching for a customer.
    printf("0. Back to main menu\n");//Displays option 0 for returning to the main menu.
    printf("Kindly enter your choice: ");//Asks the user to select one of the displayed options.

    if( scanf("%d", &choice)!=1) {//Tries to read a whole number and checks whether the input was successful.
        printf("Invalid input.Kindly try again.\n");//Tells the user that the entered value is not a valid menu number.
        int ch;//Creates a temporary variable for reading and removing the remaining unwanted input.
        while ((ch=getchar())!='\n' && ch != EOF);//Removes the remaining input until the Enter key is reached or the input ends.
        return -1;//Returns -1 to tell the main function that the menu input was invalid.
    }//Ends the input validation section.

    return choice;//Sends the selected menu number back to the main function.
}//Ends the show_customer_menu function.


//Creates a function that receives an error number and returns the matching message as text.
const char *error_message(int code) {
    switch (code) {//Checks which error or success number was received.
//Runs this section when the code is 0, meaning the operation succeeded.
        case OK:
            return "Operation Successful";

//Runs this section when the requested customer or vehicle could not be found.
        case ERR_NOT_FOUND:
            return "Sorry, customer or vehicle requested not found";

//Runs this section when the supplied information is invalid.
        case ERR_INVALID:
            return "Invalid input,kindly try again.";

//Runs this section when the requested vehicle is not available.
        case ERR_UNAVAILABLE:
            return "Requested vehicle is unfortunately unavailable";

//Runs this section when the program cannot get the memory it needs.
        case ERR_MEMORY:
            return "Sorry, memory allocation failed";

//Runs this section when a file operation fails.
        case ERR_FILE:
            return "Sorry, failure to read or write file";

//Runs this section if the function receives an error number that does not match any of the known codes
        default:
            return "Unknown error occurred,sorry";
    } // Ends the switch statement.
} // Ends the error_message function.

//Creates a function that checks whether the customer list has enough room and makes it bigger when necessary.
Customer *customer_array_capacity(Customer *list, int count, int *capacity) {
//Checks whether the capacity counter is missing or the customer count is negative.
    if (capacity == NULL || count < 0) {
        return NULL;//Returns NULL because the storage information is not safe to use.
    }//Ends the safety check.

//Checks whether there is still an empty space in the existing customer storage
    if (count < *capacity && list != NULL) {
        return list;//Returns the existing list because there is already enough room.
    }//Ends the check for available space.

    int new_capacity;//Creates a variable that will store the new storage size.

    if (list == NULL) {//Checks whether there is currently no customer storage at all.
        new_capacity = START_CAPACITY;//Gives the customer list its first storage space of 4 records.
    } else {//Runs this part if customer storage already exists but needs to become bigger.
        new_capacity = *capacity * 2;//Doubles the existing storage size so the list can hold more customers.
    }//Ends the decision about the new storage size.

    Customer *temp = realloc(list, new_capacity * sizeof(Customer));//Asks the computer to resize the existing customer storage and temporarily stores the returned address.
    if (temp == NULL) {//Checks whether the computer failed to provide the requested storage.
        return NULL;//Returns NULL to report that the storage could not be increased.
    }//Ends the memory allocation check.

    *capacity = new_capacity;//Updates the original capacity counter to show how many customers can now fit.
    return temp;//Returns the address of the new or resized customer storage.
}//Ends the customer_array_capacity function.

Customer *load_customers(const char *filename, int *count) { // Creates a function that reads customer records from a file and returns a list of customers.
    if (count == NULL) {//Checks whether the function was given a valid place to store the number of customers.
        return NULL;//Stops because the function has nowhere to report the number of loaded customers.
    }//Ends the safety check.

    *count=0;//Sets the customer count to zero before loading anything.

    FILE *file = fopen(filename, "r");//Opens the requested file in reading mode and stores the file handle.
    if (file == NULL) {//Checks whether the file could not be opened.
        printf("Information: Customer file not found. Starting with no customers\n");
        return NULL;//Returns NULL because no customer records could be loaded.
    }//Ends the file-opening check.

    char line[128];//Creates a temporary storage area that can hold one line of text from the file.
    int expected_count;//Creates a variable to store how many customer records the file says it contains.

//Reads the first line, tries to get the record count and checks that the count is not negative.
    if (fgets(line, sizeof(line), file) == NULL || sscanf(line, "%d", &expected_count) != 1 || expected_count < 0){
//Prints an error message to the error output because the first line is incorrect.
        fprintf(stderr, "There's an error in your customer file at line 1.\n");
        fclose(file);//Closes the file because we cannot safely continue reading it.
        return NULL;//Returns NULL because the customer file could not be read correctly.
    }//Ends the file-header validation.

    int capacity = START_CAPACITY;//Starts by planning enough storage for the number of customers written in the file.
    while (capacity < expected_count) {//Checks whether the planned storage is smaller than the minimum starting size.
        capacity *= 2;//Makes sure the customer storage can hold at least four records.
    }//Ends the minimum-capacity check.

    Customer *customers = malloc(capacity * sizeof(Customer));//Requests enough computer memory to store the planned number of customer records.
    if (customers == NULL) {//Checks whether the computer failed to provide that memory.
        printf("%s\n", error_message(ERR_MEMORY));//Displays the appropriate memory error message.
        fclose(file);//Closes the customer file because loading cannot continue.
        return NULL;//Returns NULL because no customer storage was created.
    }//Ends the memory allocation check.

    int loaded = 0;//Starts a counter to track how many customer records have been read successfully.

//Repeats the reading process for the number of customers recorded in the file.
    for (int i = 0; i < expected_count; i++) {
//Tries to read the next customer line and checks whether the line is missing.
        if (fgets(line, sizeof(line), file) == NULL) {
//Reports the line number where the problem occurred; the first customer record is on line 2.
            fprintf(stderr, "There's an error in your customer file at line %d.\n", i + 2);
            break;//Stops reading because the expected customer line is missing.
        }//Ends the missing-line check.

        Customer temp;//Creates a temporary customer record to hold the information being read.
        char extra;//Creates a small temporary space to detect unexpected extra information after the expected fields.

//Tries to read the customer ID, first name, last name and any unexpected extra character.
        int fields = sscanf(line, "%d %29s %29s %c",&temp.id,temp.first_name,temp.last_name,&extra);

//Checks that exactly three expected fields were found and that the customer ID is positive.
        if (fields != 3 || temp.id <= 0) {
//Reports the line containing the invalid customer record.
            fprintf(stderr, "There's an error in your customer file at line %d.\n", i + 2);
            break;//Stops reading the customer file after finding a malformed record.
        }//Ends the customer record validation.

        customers[loaded]=temp;//Copies the successfully read customer record into the next available position in the customer list.
        loaded++;//Increases the number of successfully loaded customers by one.
    }//Ends the loop that reads customer records.

    *count = loaded;//Updates the original customer counter with the number of records successfully loaded.
    fclose(file);//Closes the customer file because reading is finished.
    return customers;//Returns the address of the customer list, including any records successfully loaded.
}//Ends the load_customers function.


//Creates a function that reads vehicle information from a file and returns the vehicle list.
Vehicle *load_vehicles(const char *filename, int *count) {
    if (count == NULL) return NULL;//Stops immediately if there is no valid place to store the number of vehicles.
    *count = 0;//Starts the vehicle counter at zero before loading any records.

    FILE *file = fopen(filename, "r");//Opens the vehicle file in reading mode.
    if (file == NULL) {//Checks whether the vehicle file could not be opened.
        printf("Information: Vehicle file not found. Starting with no vehicles.\n");
        return NULL;//Returns NULL because there are no vehicle records to load.
    }//Ends the file-opening check.

    char line[256];//Creates a temporary space for reading one vehicle line from the file.
    int expected_count;//Creates a variable to hold the number of vehicles the file says it contains.

    if (fgets(line, sizeof(line),file)==NULL ||//Tries to read the first line, which should contain the number of vehicles.
        sscanf(line, "%d", &expected_count) != 1 ||//Checks whether that first line contains a whole number.
        expected_count < 0) {//Checks whether the number of vehicles is negative.
        fprintf(stderr, "There's an error in your vehicle file at line 1.\n");//Reports that the first line of the vehicle file is incorrect.
        fclose(file);//Closes the file because the header is invalid.
        return NULL;//Stops loading and reports that no vehicle list is available.
    }//Ends the header validation.

    int capacity = START_CAPACITY;//Plans enough storage for the number of vehicles stated in the file.
    while(capacity < expected_count) {//Checks whether that storage size is smaller than four.
        capacity *=2;//Reserves space for at least four vehicles.
    }//Ends the capacity check.

    //Requests enough memory to hold the planned number of vehicle records.
    Vehicle *fleet = malloc(capacity * sizeof(Vehicle));
    if (fleet == NULL) {//Checks whether the computer could not provide the requested memory.
        printf("%s\n", error_message(ERR_MEMORY));//Displays the memory allocation error message.
        fclose(file);//Closes the vehicle file.
        return NULL;//Returns NULL because the vehicle storage could not be created.
    }//Ends the memory check.

    int loaded = 0;//Starts a counter for successfully loaded vehicles.

    for (int i = 0; i < expected_count; i++) {//Repeats once for every vehicle record expected in the file.
        if (fgets(line, sizeof(line), file) == NULL) {//Tries to read the next vehicle record and checks whether it is missing.
            fprintf(stderr, "There's an error in your vehicle file at line %d.\n", i + 2);//Reports the line number where the missing vehicle record was expected.
            break;//Stops reading because the expected record is missing.
        }//Ends the missing-line check.

        Vehicle temp;//Creates a temporary vehicle record to hold the information read from the file.
        int available;//Creates a temporary whole-number variable for reading the availability value.
        char extra;//Creates a temporary character used to detect unexpected extra information.

//Tries to read the vehicle's ID, brand, model, plate, category, year, daily price, availability and any extra character.
        int fields = sscanf(line, "%d %29s %29s %9s %c %d %f %d %c",&temp.id, temp.brand, temp.model,temp.plate, &temp.category, &temp.year,&temp.price_per_day, &available, &extra);

        if (fields != 8 ||//Checks that exactly eight expected vehicle fields were read.
            temp.id <= 0 ||//Checks that the vehicle ID is a positive number.
            (temp.category != 'E' && temp.category != 'S' &&//Checks whether the category is not E and not S.
             temp.category != 'L' && temp.category != 'V') ||//Also checks whether the category is not L and not V; only E, S, L and V are allowed.
            temp.year < MIN_YEAR || temp.year > CURRENT_YEAR ||//Checks that the vehicle year is between 1990 and 2026.
            !(temp.price_per_day >= MIN_PRICE && temp.price_per_day <= MAX_PRICE) ||//Checks that the daily rental price is between 10 and 1000.
            (available != 0 && available != 1)) {//Checks that availability is either 0 or 1, not another number.
            fprintf(stderr, "There's an error in your vehicle file at line %d.\n", i + 2);//Reports the line containing the invalid vehicle information.
            break;//Stops reading the vehicle file after finding an invalid record.
        }//Ends the vehicle validation.

        temp.available = (available == 1);//Converts the number 1 into true and 0 into false for the vehicle's availability.
        fleet[loaded] = temp;//Copies the valid vehicle information into the next available position in the vehicle list.
        loaded++;//Increases the number of successfully loaded vehicles by one.
    }//Ends the vehicle-loading loop.

    *count = loaded;//Updates the original vehicle counter with the number of vehicles successfully loaded.
    fclose(file);
    return fleet;
}//Ends the load_vehicles function.


//Creates a function that checks a date and returns true if it is valid or false if it is not.
bool valid_date(Date date) {
//Checks whether the year is too early or the month is outside the range 1 to 12.
    if (date.year < MIN_YEAR || date.month < 1 || date.month > 12) {
        return false;//Rejects the date if its year or month is invalid.
    }//Ends the first date check.

//Creates a list showing how many days each month normally has.
    int days_in_month[] = {
        31, 28, 31, 30, 31, 30,//Stores the number of days in January through June.
        31, 31, 30, 31, 30, 31// Stores the number of days in July through December.
    };//Ends the list of monthly day limits.

//Adjust February for leap years.
    if ((date.year % 400 == 0) ||//Checks whether the year can be divided by 400 without leaving a remainder.
        (date.year % 4 == 0 && date.year % 100 != 0)) {//Also accepts years divisible by 4, provided they are not divisible by 100.
        days_in_month[1] = 29;//Changes February's maximum from 28 days to 29 days.
        }//Ends the leap-year check.

    return date.day >= 1 &&//Checks that the day is at least 1.
           date.day <= days_in_month[date.month - 1];//Checks that the day does not exceed the number of days in the selected month.
}//Ends the valid_date function.


//Creates a function that reads rental records from a file and returns the first rental in a linked list.
Rental *load_rentals(const char *filename) {
    FILE *file = fopen(filename, "r");
    if (file == NULL) {//Checks whether the file could not be opened.
        printf("Information: Sorry rental file not found. Starting with no rentals.\n");
        return NULL;//Returns NULL because there are no rentals to load.
    }//Ends the file-opening check.

    char line[256];//Creates temporary space for reading one line of rental information.
    int expected_count;//Creates a variable to store the number of rentals stated in the file.

    // Read the number of rentals and explains that the first line tells us how many rental records to expect.
    if (fgets(line, sizeof(line), file) == NULL ||//Tries to read the first line of the rental file.
        sscanf(line, "%d", &expected_count) != 1 ||//Checks whether the first line contains a whole number.
        expected_count < 0) {//Checks that the number of rentals is not negative.
        fprintf(stderr, "There's an error in your rental file at line 1.\n");
        fclose(file);
        return NULL;//Returns NULL because the rental information cannot be loaded safely.
        }//Ends the header validation.

//Creates the starting pointer for the rental linked list; NULL means the list is initially empty.
    Rental *head = NULL;

//Reads each rental's individual rental records.
    for (int i = 0; i < expected_count; i++) {//Repeats the reading process for every rental record expected in the file.
        Rental temp;//Creates a temporary rental record to hold the information being read.
        int insurance;//Creates a temporary whole-number variable to read the insurance value.
        int active;//Creates a temporary whole-number variable to read whether the rental is active.
        int position = 0;//Creates a counter to remember where the payment details begin in the line.

//Tries to read the next rental record and checks whether the line is missing.
        if (fgets(line, sizeof(line), file) == NULL) {
//Reports the line where the missing rental record was expected.
            fprintf(stderr, "There's an error in your rental file at line %d.\n", i + 2);
            break;
        }//Ends the missing-line check.

//Starts reading the information from the current rental line.
        int fields=sscanf(line,
//Describes the order and type of information expected in the rental line; %n records where reading reached.
            "%d %d %d %d %d %d %d %d %f %d %c %n",
            &temp.id,//Reads the rental's ID and puts it into the temporary rental record.
            &temp.vehicle_id,//Reads the ID of the vehicle being rented.
            &temp.customer_id,//Reads the ID of the customer renting the vehicle.
            &temp.start.day,//Reads the day on which the rental starts.
            &temp.start.month,//Reads the month on which the rental starts.
            &temp.start.year,//Reads the year on which the rental starts.
            &temp.days,//Reads how many days the rental will last.
            &insurance,//Reads whether the customer selected insurance.
            &temp.total_cost,//Reads the total rental cost.
            &active,//Reads whether the rental is still active.
            &temp.payment.method,//Reads the payment method, C for card or H for cash.
            &position);//Remembers the position where the payment details begin.

        if (fields != 11 ||//Checks that all eleven expected main rental fields were successfully read.
            temp.id <= 0 ||//Checks that the rental ID is positive.
            temp.vehicle_id <= 0 ||//Checks that the vehicle ID is positive.
            temp.customer_id <= 0 ||//Checks that the customer ID is positive.
            !valid_date(temp.start) ||//Checks that the rental start date is a real calendar date.
            temp.days < 1 ||//Checks that the rental lasts at least one day.
            temp.days > MAX_RENTAL_DAYS ||//Checks that the rental does not exceed the maximum of 30 days.
            (insurance != 0 && insurance != 1) ||//Checks that insurance is recorded as either 0 or 1.
            !(temp.total_cost > 0) ||//Checks that the total rental cost is greater than zero.
            (active != 0 && active != 1) ||//Checks that the rental status is either 0 or 1.
            (temp.payment.method != 'C' && temp.payment.method != 'H')) {//Checks that the payment method is either card or cash.
            fprintf(stderr, "There's an error in  your rental file at line %d.\n", i + 2);//Reports the line containing the invalid rental information.
            break;
            }//Ends the main rental validation.

//Checks that the saved card payment contains exactly 16 digits and no extra information.
        if (temp.payment.method == 'C') {
            char extra;//Creates a temporary character to help detect unexpected extra information.
//Checks that the saved card payment contains exactly 16 digits and no extra information.
            if (sscanf(line + position, "%16s %c",temp.payment.details.card_number, &extra) != 1 ||
                strlen(temp.payment.details.card_number) != CARD_DIGITS ||
//Checks that all 16 characters are numbers from 0 to 9.
               strspn(temp.payment.details.card_number, "0123456789") != CARD_DIGITS) {
//Reports the line containing the invalid card information.
                fprintf(stderr, "Sorry, there's an error in  your  rental file at line %d.\n", i + 2);
                break;
               }//Ends the card validation.
        } else {//Runs this part if the customer paid using cash.
            char extra;

//Reads the cash amount from the part of the line where payment details begin.
            if (sscanf(line + position, "%f %c",
           &temp.payment.details.cash_given, &extra) != 1 ||
    temp.payment.details.cash_given < 0.0f) {
//Reports the line containing the invalid cash information.
                fprintf(stderr, "There's an error in your rental file at line %d.\n", i + 2);
                break;
    }//Ends the cash validation.
        }//Ends the decision between card payment and cash payment.

//Copies the insurance value into the rental record.
        temp.insurance = insurance;
        temp.active = active;//Copies the rental status into the rental record.
        temp.next=NULL;//Sets the next-rental pointer to NULL because this temporary record is not connected to another rental yet.

//Create a new linked-list node used to create a permanent rental record in memory.
        Rental *new_node = malloc(sizeof(Rental));//Asks the computer for enough memory to store one complete rental record.

//Checks whether the computer failed to provide the memory.
        if (new_node == NULL) {
            printf("%s\n", error_message(ERR_MEMORY));
            break;
        }//Ends the memory check.

//Copies all the temporary rental information into the newly created memory space.
        *new_node = temp;

//Insert the new node at the beginning that the new rental will become the first rental in the linked list.
        new_node->next = head;//Connects the new rental to the rental that was previously first in the list.
        head = new_node;//Makes the new rental the first rental in the linked list.
    }//Ends the loop that loads all rental records.

    fclose(file);
    return head;//Returns the first rental in the linked list so the rest of the program can use it.
}//Ends the load_rentals function.

//Creates a function that saves all vehicles, customers and rentals and returns a success or error code.
int save_all(const Vehicle *fleet, int vc, const Customer *cust, int cc, const Rental *head) {
    FILE *file;//Creates a file pointer that will be used to open and work with each data file.
    const Rental *current;//Creates a pointer for moving through the rental list without changing its records.
    int rental_count = 0;//Starts a counter that will be used to count how many rentals exist.

//Checks whether the vehicle or customer count is negative.
    if (vc < 0 || cc < 0 ||
        (vc > 0 && fleet == NULL) ||
        (cc > 0 && cust == NULL)) {
        return ERR_INVALID;
        }//Ends the initial validation.

//Beginning of the section responsible for saving vehicle information.
//Opens vehicles.txt in writing mode; this creates the file if needed or replaces its previous contents.
    file = fopen(VEHICLES_FILE, "w");
    if (file == NULL) return ERR_FILE;
    fprintf(file, "%d\n", vc);

//Repeats once for every vehicle in the vehicle list.
    for (int i = 0; i < vc; i++) {
//Writes one vehicle record in the required order, with spaces separating the fields.
        fprintf(file, "%d %s %s %s %c %d %.2f %d\n",
                fleet[i].id,//Writes the vehicle's ID.
                fleet[i].brand,//Writes the vehicle's brand.
                fleet[i].model,//Writes the vehicle's model.
                fleet[i].plate,//Writes the vehicle's registration plate.
                fleet[i].category,//Writes the vehicle's category letter.
                fleet[i].year,//Writes the vehicle's manufacturing year.
                fleet[i].price_per_day,//Writes the vehicle's daily rental price using two decimal places.
                fleet[i].available);//Writes whether the vehicle is available, using 1 for true and 0 for false.
    }//Ends the loop that saves all vehicle records.

//Checks whether an error occurred while writing to the vehicle file.
    if (ferror(file)) {
        fclose(file);//Closes the vehicle file before reporting the failure.
        return ERR_FILE;//Returns the file error code because writing did not finish correctly.
    }//Ends the writing-error check.

//Closes the vehicle file and checks whether closing it was successful
    if (fclose(file) != 0) {
        return ERR_FILE;
    }//Ends the closing check.
    printf(" %d vehicles have been saved.\n", vc);

//Section responsible for saving customer information.
    file = fopen(CUSTOMERS_FILE, "w");
    if (file == NULL) return ERR_FILE;
    fprintf(file, "%d\n", cc);

//Repeats once for every customer in the customer list.
    for (int i = 0; i < cc; i++) {
        fprintf(file, "%d %s %s\n",//Writes the customer's information in the required order.
                cust[i].id,//Writes the customer's ID.
                cust[i].first_name,//Writes the customer's first name.
                cust[i].last_name);//Writes the customer's last name.
    }//Ends the loop that saves the customer records.

//Checks whether something went wrong while writing customer information.
    if (ferror(file)) {
        fclose(file);
        return ERR_FILE;
    }//Ends the writing-error check.

//Closes the customer file and checks whether closing succeeded.
    if (fclose(file) != 0) {
        return ERR_FILE;
    }//Ends the closing check.
    printf(" %d customers have been saved.\n", cc);

//Section that counts rental records.
    current = head; //Places the current pointer at the first rental in the linked list.

//Keeps counting while current points to an existing rental.
    while (current != NULL) {
        rental_count++;
        current = current->next;//Moves to the next rental in the linked list.
    }//Ends the counting loop when the list has no more rentals.


//Section that saves rental information.
    file = fopen(RENTALS_FILE, "w");
    if (file == NULL) return ERR_FILE;
    fprintf(file, "%d\n", rental_count);
    current = head;//Moves the current pointer back to the first rental so we can save every record.

//Repeats while there is another rental to save.
    while (current != NULL) {
//Writes the main rental information in the required order.
        fprintf(file, "%d %d %d %d %d %d %d %d %.2f %d %c ",
                current->id,//Writes the rental's ID.
                current->vehicle_id,//Writes the ID of the rented vehicle.
                current->customer_id,//Writes the ID of the customer who rented the vehicle.
                current->start.day,//Writes the day the rental begins.
                current->start.month,//Writes the month the rental begins.
                current->start.year,//Writes the year the rental begins.
                current->days,//Writes the number of rental days.
                current->insurance,//Writes whether insurance was selected.
                current->total_cost,//Writes the total rental cost using two decimal places.
                current->active,//Writes whether the rental is still active.
                current->payment.method);//Writes C for card or H for cash.

//Saves the payment details according to the payment method.
        if (current->payment.method == 'C') {
            fprintf(file, "%s\n",current->payment.details.card_number);
        } else {//Runs this part if the rental was paid for in cash.
            fprintf(file, "%.2f\n",current->payment.details.cash_given);
        }//Ends the payment-method decision.
        current = current->next;//Moves to the next rental so it can also be saved.
    }//Ends the loop that saves all rental records.

//Checks whether an error occurred while writing rental information.
    if (ferror(file)) {
        fclose(file);
        return ERR_FILE;
    }//Ends the writing-error check.

//Closes the rental file and checks whether closing succeeded:
    if (fclose(file) != 0) {
        return ERR_FILE;
    }//Ends the closing check.
    printf("%d rentals have been saved.\n", rental_count);
    return OK;
}//Ends the save_all function.

//Creates a function that displays the main menu and returns the option selected by the user.
int show_main_menu(const Vehicle *fleet, int count) {
    int available = 0;
    int choice;
//Counts the vehicles that are currently available.
    for (int i = 0; i < count; i++) {
        if (fleet[i].available) {
            available++;
        }
    }
//Main Menu:
    printf("\n==========================================\n");
    printf("       DRIVEEASY RENTAL AGENCY v1.0\n");
    printf("==========================================\n");
    printf(" Vehicles: %d | Available: %d | Rented: %d\n",count, available, count - available);
    printf("------------------------------------------\n");
    printf("  1. Vehicle management\n");
    printf("  2. Customer management\n");
    printf("  3. Rentals & returns\n");
    printf("  4. Save data\n");
    printf("  5. Load data\n");
    printf("  0. Exit\n");
    printf("------------------------------------------\n");
    printf("Your choice: ");
//Clears invalid input and returns -1 if the user does not enter a valid menu number.
    if (scanf("%d", &choice) != 1) {
        int ch;
        while ((ch = getchar()) != '\n' && ch != EOF);
        return -1;
    }
//Clears any remaining input and returns the selected menu option.
    int ch;
    while ((ch = getchar()) != '\n' && ch != EOF);
    return choice;
}

/* VEHICLE MANAGEMENT FUNCTIONS */
void clear_buffer(void){
    int c;
    while((c=getchar()) != '\n' && c!=EOF);
}

Vehicle *add_vehicle(Vehicle *fleet,int*count){
    Vehicle v; /*tempory struct to store new struct*/

    /*BRAND*/
    printf("Enter Brand(without space): ");
    if(scanf(" %29s",v.brand)!=1){
        clear_buffer();
    /*Stops the addition of the new vehicle if the input in model is a wrong inout type including EOF*/
        return fleet;
    }
    /*Make sure there are no extra trailing characters*/
        clear_buffer();


    /*MODEL*/
    printf("Enter model (without space): ");
    if(scanf(" %29s",v.model)!=1){
        clear_buffer();
    /*Stops the addition of the new vehicle if the input in model is a wrong inout type including EOF*/
        return fleet;
    }
    /*Make sure there are no extra trailing characters*/
    clear_buffer();

    /*PLATE*/
    bool plate_exists;
    /*A do-while that re-prompts user to input plate number again if it already exists.*/
    do{
        plate_exists= false;
        printf("Enter plate: ");
        /*A loop to make sure plate doesn't already exist.(is unique)*/
        scanf(" %9s",v.plate);
       /*Make sure there are no extra trailing characters*/
        clear_buffer();
            for (int i=0;i<*count;i++){
                if (strcmp(v.plate,fleet[i].plate)==0){
                    plate_exists = true;
                    printf("Plate number already exists. ");
                    break;
                }

    }}while(plate_exists);

    /*CATEGORY*/
    printf("Enter category: (E/S/L/V): ");
    scanf(" %c",&v.category);
    /*Make sure there are no extra trailing characters*/
    clear_buffer();
    /*Validating input*/
    while(v.category!= 'E' && v.category!= 'e' && v.category!= 'S'&& v.category!= 's' && v.category!= 'L' && v.category!= 'l' && v.category!= 'V' && v.category!= 'v'){
     printf("Invalid category. Enter (E/S/L/V)\n");
     printf("Enter category: ");
     scanf(" %c",&v.category);
    /*Make sure there are no extra trailing characters*/
    clear_buffer();

    }

    /*YEAR*/
    printf("Year: (%d - %d)", MIN_YEAR,CURRENT_YEAR);
    while(scanf("%d", &v.year)!=1 || v.year<MIN_YEAR || v.year>CURRENT_YEAR){
        clear_buffer();
        printf("Year must be within %d-%d\n",MIN_YEAR,CURRENT_YEAR);
        printf("Year: ");
    }
    /*Make sure there are no extra trailing characters*/
    clear_buffer();


    /*PRICE_PER_DAY*/
    printf("Enter price per day between %.2f - %.2f: ",MIN_PRICE,MAX_PRICE);

    /*Validates user's input making sure it isn't a letter or out of range.*/
    while(scanf("%f", &v.price_per_day)!=1 ||v.price_per_day< MIN_PRICE || v.price_per_day>MAX_PRICE){
     clear_buffer();
     printf("Price must be within %.2f - %.2f\n",MIN_PRICE,MAX_PRICE);
     printf("Enter price per day between %.2f - %.2f: ",MIN_PRICE,MAX_PRICE);
    }
    /*Make sure there are no extra trailing characters*/
    clear_buffer();

    /*ID*/ //
    int max=0;
    for(int i=0;i<*count;i++){
        if(fleet[i].id >max){
            max = fleet[i].id;
        }
    }
    v.id=max+1;

    /*AVAILABLE*/
    v.available=true;

    /*MEMORY REALLOCATION*/
   /*Makes sure that current capacity is always multiplied by 2,making sure capacity > *count.*/
    int capacity = START_CAPACITY;
    while (capacity < *count){
        capacity *=2;
    }
    if (capacity==*count){
        Vehicle *tmp= realloc(fleet,capacity*2*sizeof(Vehicle));
        if (tmp == NULL){
            printf("Memory allocation Failed!!\n");
            /*Old struct/array is being protexted in the main()*/
            return NULL;
        }
        if(tmp!=NULL){
        fleet=tmp;
        }
    }

    /*ASSIGNING V TO END OF FLEET*/

     /*stores new vehicle in the count's number*/
    fleet[*count]=v;
    /*Increases count*/
    (*count)++;
    printf("Vehicle with ID %d added successfully\n",v.id);
    return fleet;
    }

Vehicle *find_vehicle_by_id(Vehicle *fleet, int count, int id){
    for (int i=0;i<(count);i++){
        if(fleet[i].id==id){
            return &fleet[i];
        }
    }
    return NULL;
}

void print_vehicle(const Vehicle*v){
    if (v==NULL){
        printf("Vehicle doesn't exist!\n");
        return;
    }
    printf(" Vehicle info:\nID: %d\nBrand: %s\nModel: %s\nPlate: %s\nCategory: %s\nYear: %d\nPrice_per_day: %.2f\nAvailable: %s\n", v->id,v->brand,v->model,v->plate,category_name(v->category),v->year,v->price_per_day,v->available ? "Available" : "Rented");
}

void list_vehicles(const Vehicle *fleet,int count,bool only_available){
    if (count==0){
        printf("The fleet is empty.No vehicles available!\n");
        return;
    }

    printf("%-4s %-15s %-15s %-11s %-11s %-6s %-8s %-10s\n",
         "ID", "Brand", "Model","Plate", "Category","Year", "Eur/day", "Status");
    int show=0;
    for(int i=0;i<count;i++){
        /*Skips rented vehicles.*/
        if(only_available && fleet[i].available==false){
            continue;
        }
    printf("%-4d %-15s %-15s %-11s %-11s %-6d %-8.2f %-10s\n",
      fleet[i].id,
      fleet[i].brand,
      fleet[i].model,
     fleet[i].plate,
     category_name(fleet[i].category),
     fleet[i].year,
     fleet[i].price_per_day,
     fleet[i].available ? "Available" : "Rented");
    show++;/*Counts number of available cars.*/
}
if(show==0){
    printf("No vehicles are available!!\n");
}
}

int update_price(Vehicle*fleet,int count, int id){
    for(int i=0;i<count;i++){
        if(id==fleet[i].id){
            /*making a temporary variable for fleet[i].price_per_day so we don't lose the original incase of wrong input*/
            float new_price=0;
            printf("Input price.(Price must be within %.2f - %.2f): \n",MIN_PRICE,MAX_PRICE);
            if(scanf("%f", &new_price)!=1 ||new_price< MIN_PRICE || new_price>MAX_PRICE){
                /*Make sure there are no extra trailing characters*/
                clear_buffer();
                printf("Wrong price\n");
                return ERR_INVALID;
            }
            fleet[i].price_per_day=new_price;
            return OK;
        }
    }
    /*If id doesn't exist*/
    printf("Vehicle with ID %d doesn't exist.\n",id);
    return ERR_NOT_FOUND;
}

int remove_vehicle(Vehicle *fleet,int *count,int id){
    for (int i=0;i<*count;i++){
        if(fleet[i].id==id){
            if(!fleet[i].available){
                printf("This vehicle has been rented so you can't remove it!!\n");
                return ERR_UNAVAILABLE;
            }
            char confirm;
            printf("Are you sure you want to remove %s with ID: %d(y/n)",fleet[i].brand,fleet[i].id);
            while(scanf(" %c",&confirm)!=1 ||(confirm != 'Y' && confirm != 'y' && confirm != 'N' && confirm!='n')){
            /*Make sure there are no extra trailing characters*/
                clear_buffer();
                printf("Invalid input!!(Enter Y/y or N/n)\n");
                printf("Are you sure you want to remove %s with ID %d",fleet[i].brand,fleet[i].id);
            }
            /*Make sure there are no extra trailing characters*/
             clear_buffer();
            if(confirm !='Y' && confirm !='y'){
                printf("Removal camcelled\n");
                return OK;
            }
            /*Replaces each index with the index before it and reduces *count afterwards*/
            for(int j=i;j<*count-1;j++){
                fleet[j]=fleet[j+1];
            }
            (*count)--;
            return OK;
    }
    }
    printf("Vehicle with ID %d doesn't exist.\n",id);
    return ERR_NOT_FOUND;
}

void swap_vehicles(Vehicle *a,Vehicle *b){
    /*swapping values of a and b*/
    Vehicle t = *a;
    *a=*b;
    *b=t;
}

void sort_by_price(Vehicle *fleet,int count){
    for(int pass=0;pass<count-1;pass++){
        int swapped=0;
        for (int i=0;i<count-1-pass;i++){
            if(fleet[i].price_per_day>fleet[i+1].price_per_day){
              swap_vehicles(&fleet[i],&fleet[i+1]);
              swapped=1;
            }
        }
        if (swapped==0){
            break;
        }
    }
    /*prints all vehicles sorted from lowest price to highest*/
    list_vehicles(fleet,count,false);
    }

const char *category_name(char category){
    switch (category){
        case 'E':
        return "Economy";
        case 'e':
        return "Economy";

        case 'S':
        return "SUV";
        case 's':
        return "SUV";

        case 'L':
        return "Luxury";
        case 'l':
        return "Luxury";

        case 'V':
        return "Van";
        case 'v':
        return "Van";

        default:
        return "Unknown";
    }
}
float insurance_per_day(char category){
    switch(category){
        case 'E':
        return 5.00;
        case 'e':
        return 5.00;

        case 'S':
        return 8.00;
        case 's':
        return 8.00;

        case 'L':
        return 15.00;
        case 'l':
        return 15.00;

        case 'V':
        return 10.00;
        case 'v':
        return 10.00;

        default:
        return 0.00;
    }
}

int show_vehicle_menu(void){
    printf("---   VEHICLE MANAGEMENT   ---\n");
    printf(" 1. Add a vehicle.\n"
            "2. List all vehicles\n"
            "3. List available vehicles\n"
            "4. Find vehicle by ID\n"
            "5. Update daily price\n"
            "6. Remove a vehicle\n"
            "7. Sort fleet by daily price\n"
            "0. Back to main menu\n"
    );
    int choice;
    while(scanf("%d",&choice)!=1 || choice < 0 || choice >7 ){
        /*Make sure there are no extra trailing characters*/
        clear_buffer();
        printf("Choose number between 0-7!\n");
        printf("Your choice: ");
    }
    /*Make sure there are no extra trailing characters*/
    clear_buffer();
    return choice;
}


/* RENTAL MANAGEMENT FUNCTIONS */
/* Shows the rentals menu, asks for a choice until it is between 0 and 3,
   and returns it. Returns 0 (back) if input ends. */
int show_rental_menu()
{
    int choice;
    char line[50];

    printf("\n--- RENTALS & RETURNS ---\n");
    printf("1. Rent a vehicle\n");
    printf("2. Return a vehicle\n");
    printf("3. List active rentals\n");
    printf("0. Back to main menu\n");
    do
    {
        printf("Enter Your Choice: ");
        if (fgets(line, sizeof(line), stdin) == NULL)
        {
            return 0;
        }
        if (sscanf(line, "%d", &choice) != 1 || choice < 0 || choice > 3)
        {
            printf("Error: Enter a number from 0 to 3.\n");
            choice = -1;
        }
    } while (choice < 0 || choice > 3);
    return choice;
}

/* Returns how many days a month has. February has 29 days in a leap year
   (divisible by 4 but not by 100, or divisible by 400), otherwise 28. */
int days_in_month(int month, int year)
{
    switch (month)
    {
    case 2:
        if ((year % 4 == 0 && year % 100 != 0) || year % 400 == 0)
        {
            return 29;
        }
        return 28;
    case 4:
    case 6:
    case 9:
    case 11:
        return 30;
    default:
        return 31;
    }
}

/* Creates a new rental node with malloc, copies the data into it and puts
   it at the front of the list. Returns the new head, or NULL if there is
   no memory left (the old list is not changed). */
Rental *add_rental(Rental *head, Rental data)
{

//ASSIGNMENT OF MEMORY
    Rental *node = malloc(sizeof(Rental));
    if (node == NULL)
    {
        return NULL;
    }
    *node = data;
    node->next = head;
    return node;
}

/* Goes through the rental list and returns the active rental for the given
   vehicle, or NULL if the vehicle is not rented at the moment. */
Rental *find_active_rental(Rental *head, int vehicle_id)
{
    Rental *current = head;
    while (current != NULL)
    {
        if (current->active && current->vehicle_id == vehicle_id)
        {
            return current;
        }
        current = current->next;
    }
    return NULL;
}

/* Calculates the rental price: daily price times days, plus insurance per
   day times days if the customer wants insurance. Returns the total. */
float calculate_rental_cost(const Vehicle *v, int days, bool insurance)
{
    float total = v->price_per_day * days;
    if (insurance)
    {
        total += insurance_per_day(v->category) * days;
    }
    return total;
}

/* Frees every node in the rental list. The next pointer is saved before
   each node is freed, because it can't be read after free. */
void free_rentals(Rental *head)
{
    Rental *current = head;

    while (current != NULL)
    {
        Rental *next = current->next;
        free(current);
        current = next;
    }
}

/* Asks for the payment method (card or cash), checks the details and saves
   them in the payment. Invalid input is asked again. Returns OK on success,
   or ERR_INVALID if input ends. */

int process_payment(Payment *p, float amount_due)
{
    char line[50];
    char method = ' ';

    printf("\n--- PAYMENT ---\n");
    printf("Amount due: %.2f EUR\n", amount_due);

//ASK FOR THE METHOD UNTIL IT IS C OR H
    do
    {
        printf("Payment method (C = card, H = cash): ");
        if (fgets(line, sizeof(line), stdin) == NULL)
        {
            return ERR_INVALID;
        }
        if (sscanf(line, " %c", &method) != 1)
        {
            method = ' ';
        }
        if (method == 'c')
            method = 'C';
        if (method == 'h')
            method = 'H';
        if (method != 'C' && method != 'H')
        {
            printf("Error: please enter C or H.\n");
        }
    } while (method != 'C' && method != 'H');

    p->method = method;

    switch (method)
    {
    case 'C':
    {
//READ AS TEXT THEN CHECK IF DIGITS IS 16
        char card[50];

//GET CARD DETAILS THEN RE-PROMPT IF INPUT IS INVALID
        do
        {
            printf("Card number (16 digits): ");
            if (fgets(line, sizeof(line), stdin) == NULL)
            {
                printf("Invalid Input!");
                return ERR_INVALID;
            }
            if (sscanf(line, "%49s", card) != 1)
            {
                printf("Error: No card number entered.\n");
                printf("Please Try Again!");
                continue;
            }
            if (strlen(card) != CARD_DIGITS)
            {
                printf("Error: The card number Must have exactly %d digits.\n", CARD_DIGITS);
                printf("Please Try Again!");
                continue;
            }
            bool all_digits = true;
            for (int i = 0; i < CARD_DIGITS; i++)
            {
                if (card[i] < '0' || card[i] > '9')
                {
                    all_digits = false;
                }
            }

            if (!all_digits)
            {
                printf("Error: The card number may only contain digits.\n");
                printf("Please Try Again.\n");
                continue;
            }

            strcpy(p->details.card_number, card);
            printf("Card Payment Accepted.\n");
            return OK;
        } while (true);
    }
    case 'H':
    {
//READ THE AMOUNT THEN CHECK IF IT IS ENOUGH THEN PRINT CHANGE
//INVALID INPUTS ARE RE-PROMPTED
        float cash;

        do
        {
            printf("Cash given (EUR): ");
            if (fgets(line, sizeof(line), stdin) == NULL)
            {
                printf("Error: Inalid Input");
                return ERR_INVALID;
            }
            if (sscanf(line, "%f", &cash) != 1)
            {
                printf("Error: the amount must be a number.\n");
                printf("Please Try Again!");
                continue;
            }
            if (cash < amount_due)
            {
                printf("Error: Not enough cash (%.2f EUR is due).\n", amount_due);
                printf("\nPlease Try Again!");
                continue;
            }
            p->details.cash_given = cash;
            printf("Change: %.2f EUR\n", cash - amount_due);
            return OK;

        } while (true);
    }
    default:
        return ERR_INVALID;
    }
}

/* Calculates the late fee: extra days times daily price times
   LATE_FEE_FACTOR. Returns 0 if the car came back on time or early. */
float calculate_late_fee(const Vehicle *v, int booked, int actual)
{
    // NO LATE FEE IF RENTAL IS RETURNED EARLY
    if (actual <= booked)
    {
        return 0.0f;
    }
    return (actual - booked) * v->price_per_day * LATE_FEE_FACTOR;
}

/*
 * Rents a vehicle to a customer. It asks for the customer, the vehicle,
 * the start date, the number of days and whether the customer wants
 * insurance. Then it shows the price breakdown, takes the payment, adds
 * the new rental to the list and marks the vehicle as rented.
 *
 * Parameters:
 *   fleet          - the array of all vehicles
 *   vehicle_count  - how many vehicles are in the fleet
 *   customers      - the array of all customers
 *   customer_count - how many customers there are
 *   head           - the first rental in the linked list (can be NULL)
 *
 * Returns: the new head of the rental list. If the rental is cancelled,
 * the payment fails or memory runs out, it returns the old head and
 * nothing is changed.
 *
 * Assumption: when the user types something invalid, they see an error
 * and are asked again instead of being sent back to the menu. This way
 * they don't lose what they already typed. They can type 0 at the
 * customer or vehicle ID to cancel, which is safe because IDs start at 1.
 */

Rental *rent_vehicle(Vehicle *fleet, int vehicle_count,
                     Customer *customers, int customer_count,
                     Rental *head)
{
    char line[50];

//R1: ASK FOR CUSTOMER ID THEN RE-PROMPT IF INPUT IS INVALID
    int customer_id;
    Customer *customer = NULL;

    do
    {
        printf("Enter customer ID (0 to cancel):");
        if (fgets(line, sizeof(line), stdin) == NULL)
        {
            printf("Customer Id should not be empty!");
            return head;
        }
        if (sscanf(line, "%d", &customer_id) != 1)
        {
            printf("Error: the ID must be a number.\n");
            continue;
        }
        if (customer_id == 0)
        {
            printf("Rental cancelled.\n");
            return head;
        }

//THE CUSTOMER MUST EXIST
        customer = find_customer_by_id(customers, customer_count, customer_id);
        if (customer == NULL)
        {
            printf("Error: customer not found.\n");
            continue;
        }

        break;
    } while (true);

//R1: ASK FOR VEHICLE ID
    int vehicle_id;
    Vehicle *vehicle = NULL;

    do
    {
        printf("Enter vehicle ID (0 to cancel): ");
        if (fgets(line, sizeof(line), stdin) == NULL)
        {
            printf("Input Ended. Vehicle Id should not be empty!");
            return head;
        }
        if (sscanf(line, "%d", &vehicle_id) != 1)
        {
            printf("Error: the ID must be a number.\n");
            continue;
        }
        if (vehicle_id == 0)
        {
            printf("Input Ended. Rental Cancelled! \n");
            return head;
        }

//THE VEHICLE MUST EXIST AND BE AVAILABLE
        vehicle = find_vehicle_by_id(fleet, vehicle_count, vehicle_id);
        if (vehicle == NULL)
        {
            printf("Error: vehicle not found.\n");
            continue;
        }
        if (!vehicle->available)
        {
            printf("Error: this vehicle is already rented.\n");
            continue;
        }

        break;
    } while (true);

//R2: START DATE (DD MM YYYY, ASKED ONE PART AT A TIME)
    Date starting_date;
    bool date_ok;

    do
    {
        do
        {
            printf("Enter day: ");
            fgets(line, sizeof(line), stdin);
            if (sscanf(line, "%d", &starting_date.day) != 1 || starting_date.day < 1 || starting_date.day > 31)
            {
                printf("Error: Days must be between 1 to 31\n");
                starting_date.day = 0;
            }
        } while (starting_date.day < 1 || starting_date.day > 31);

        do
        {
            printf("Enter month: ");
            fgets(line, sizeof(line), stdin);
            if (sscanf(line, "%d", &starting_date.month) != 1 ||
                starting_date.month < 1 || starting_date.month > 12)
            {
                printf("Error: Month must be between 1 to 12\n");
                starting_date.month = 0;
            }
        } while (starting_date.month < 1 || starting_date.month > 12);

        do
        {
            printf("Enter year (%d-%d): ", CURRENT_YEAR, CURRENT_YEAR + 5);
            fgets(line, sizeof(line), stdin);
            if (sscanf(line, "%d", &starting_date.year) != 1 ||
                starting_date.year < CURRENT_YEAR ||
                starting_date.year > CURRENT_YEAR + 5)
            {
                printf("Error: The year must be between %d and %d\n", CURRENT_YEAR, CURRENT_YEAR + 5);
                starting_date.year = 0;
            }
        } while (starting_date.year < CURRENT_YEAR ||
                 starting_date.year > CURRENT_YEAR + 5);

        date_ok = starting_date.day <=
                  days_in_month(starting_date.month, starting_date.year);
        if (!date_ok)
        {
            printf("Error: That month does not have %d days. "
                   "Enter the date again.\n",
                   starting_date.day);
        }
    } while (!date_ok);

//R3: HOW MANY DAYS DO THEY WANT TO RENT THE VEHICLE FOR
    int days;
    do
    {
        printf("Enter the number of days (1-%d): ", MAX_RENTAL_DAYS);
        fgets(line, sizeof(line), stdin);
        if (sscanf(line, "%d", &days) != 1 || days < 1 || days > MAX_RENTAL_DAYS)
        {
            printf("Error: Number of days must be between 1 and %d\n", MAX_RENTAL_DAYS);
            days = 0;
        }
    } while (days < 1 || days > MAX_RENTAL_DAYS);

//R3: ASK THE CUSTOMER IF THEY WANT INSURANCE
    char answer;
    do
    {
        printf("Does the customer want insurance? (y/n): ");
        fgets(line, sizeof(line), stdin);
        if (sscanf(line, " %c", &answer) != 1 ||
            (answer != 'y' && answer != 'Y' && answer != 'n' && answer != 'N'))
        {
            printf("Error: enter either y or n!\n");
            answer = ' ';
        }
    } while (answer != 'y' && answer != 'Y' &&
             answer != 'n' && answer != 'N');
    bool insurance = (answer == 'y' || answer == 'Y');

//R4: CALCULATE THE COST AND INCLUDE INSURANCE IF THE CUSTOMER WANTS IT
    float base = vehicle->price_per_day * days;
    float insurance_cost = 0.0f;
    if (insurance)
    {
        insurance_cost = insurance_per_day(vehicle->category) * days;
    }
    float total_cost = calculate_rental_cost(vehicle, days, insurance);

//R4: PRINT THE PRICE BREAKDOWN
    printf("\n--- PRICE BREAKDOWN ---\n");
    printf("Customer:   %s %s\n", customer->first_name, customer->last_name);
    printf("Vehicle:    %s %s\n", vehicle->brand, vehicle->model);
    printf("Start date: %02d.%02d.%04d\n",
           starting_date.day, starting_date.month, starting_date.year);
    printf("Base price: %8.2f EUR  (%d days x %.2f)\n",
           base, days, vehicle->price_per_day);
    printf("Insurance:  %8.2f EUR\n", insurance_cost);
    printf("Total:      %8.2f EUR\n", total_cost);

//PAYMENT
    Payment payment;
    if (process_payment(&payment, total_cost) != OK)
    {
        printf("Payment failed. The rental was not created.\n");
        return head;
    }

//R5: NEW RENTAL ID SHOULD BE EQUAL TO LARGEST EXISTING ID + 1
    int max_id = 0;
    const Rental *current = head;
    while (current != NULL)
    {
        if (current->id > max_id)
        {
            max_id = current->id;
        }
        current = current->next;
    }

//R5: ASSIGN THE DETAILS TO THE RENTAL STRUCT
    Rental newRental;
    newRental.id = max_id + 1;
    newRental.vehicle_id = vehicle_id;
    newRental.customer_id = customer_id;
    newRental.start = starting_date;
    newRental.days = days;
    newRental.insurance = insurance;
    newRental.total_cost = total_cost;
    newRental.payment = payment;
    newRental.active = true;
    newRental.next = NULL;

//R5: ADD IT TO THE LIST
    Rental *new_head = add_rental(head, newRental);
    if (new_head == NULL)
    {
        printf("Error: out of memory. The rental was not created.\n");
        return head;
    }

//R5: MARK THE VEHICLE AS RENTED
    vehicle->available = false;
    printf("Rental %d created.\n", newRental.id);
    return new_head;
}

/* Returns a rented vehicle. Asks for the vehicle ID (asks again if it is
   invalid, 0 cancels) and the number of days the car was actually kept.
   If the car is late, it charges a late fee, takes a payment and adds the
   fee to the rental's total. Then it closes the rental and makes the
   vehicle available again.
   Returns OK on success or when cancelled, ERR_INVALID if input ends or
   the payment fails.
   Assumption: returning early is allowed, but there is no refund for the
   unused days. */

int return_vehicle(Vehicle *fleet, int vehicle_count, Rental *head)
{
    char line[50];

//T1: ASK FOR THE VEHICLE ID
    int vehicle_id;
    Vehicle *vehicle = NULL;
    Rental *rental = NULL;

    do
    {
        printf("Enter vehicle ID (0 to cancel): ");
        if (fgets(line, sizeof(line), stdin) == NULL)
        {
            printf("Input ended. Return cancelled.\n");
            return ERR_INVALID;
        }
        if (sscanf(line, "%d", &vehicle_id) != 1)
        {
            printf("Error: the ID must be a number.\n");
            continue;
        }
        if (vehicle_id == 0)
        {
            printf("Return cancelled.\n");
            return OK;
        }

//T1: THE VEHICLE MUST EXIST AND MUST CURRENTLY BE RENTED
        vehicle = find_vehicle_by_id(fleet, vehicle_count, vehicle_id);
        if (vehicle == NULL)
        {
            printf("Error: vehicle not found.\n");
            continue;
        }
        rental = find_active_rental(head, vehicle_id);
        if (rental == NULL)
        {
            printf("Error: this vehicle is not rented at the moment.\n");
            continue;
        }
        break;
    } while (true);

//T2: ASK FOR THE ACTUAL NUMBER OF DAYS
    int actual_days;
    do
    {
        printf("Booked days: %d. Actual days kept: ", rental->days);
        if (fgets(line, sizeof(line), stdin) == NULL)
        {
            printf("Input ended. Return cancelled.\n");
            return ERR_INVALID;
        }
        if (sscanf(line, "%d", &actual_days) != 1 || actual_days < 1)
        {
            printf("Error: the number of days must be at least 1.\n");
            actual_days = 0;
        }
    } while (actual_days < 1);

//T3: LATE FEE
    float late_fee = calculate_late_fee(vehicle, rental->days, actual_days);

//T4: IF LATE, TAKE A PAYMENT AND ADD THE FEE TO THE TOTAL
    if (late_fee > 0.0f)
    {
        printf("Late by %d day(s): late fee %.2f EUR\n",
               actual_days - rental->days, late_fee);

        Payment late_payment;
        if (process_payment(&late_payment, late_fee) != OK)
        {
            printf("Payment failed. The vehicle was not returned.\n");
            return ERR_INVALID;
        }
        rental->total_cost += late_fee;
    }
    else
    {
        printf("Returned on time. No late fee.\n");
    }

//T5: CLOSE THE RENTAL AND FREE THE VEHICLE
    rental->active = false;
    vehicle->available = true;
    printf("Vehicle %d returned. Final cost of rental %d: %.2f EUR\n",
           vehicle->id, rental->id, rental->total_cost);
    return OK;
}

/* Prints all rentals that are still active as a table: rental ID, vehicle,
   customer, start date, days, total cost and payment details. If a vehicle
   or customer can't be found, "unknown" is printed. If no rental is active,
   it prints a message instead. */
void print_active_rentals(const Rental *head, const Vehicle *fleet, int vc, const Customer *customers, int cc)
{
    const Rental *current = head;
    int active_count = 0;
    while (current != NULL)
    {
        if (current->active)
        {
//FIND THE VEHICLE OF THIS RENTAL
            const Vehicle *vehicle = NULL;
            for (int i = 0; i < vc; i++)
            {
                if (current->vehicle_id == fleet[i].id)
                {
                    vehicle = &fleet[i];
                }
            }

//FINDS THE CUSTOMER OF THIS RENTAL
            const Customer *customer = NULL;
            for (int i = 0; i < cc; i++)
            {
                if (current->customer_id == customers[i].id)
                {
                    customer = &customers[i];
                }
            }

//PRINT THE HEADER BEFORE THE FIRST ACTIVE RENTAL
            if (active_count == 0)
            {
                printf("%-4s %-12s %-12s %-12s %-12s %-10s %4s %10s  %s\n",
                       "ID", "Brand", "Model", "First name", "Last name",
                       "Start", "Days", "Total EUR", "Payment");
            }
            active_count++;

            printf("%-4d ", current->id);
            if (vehicle != NULL)
            {
                printf("%-12s %-12s ", vehicle->brand, vehicle->model);
            }
            else
            {
                printf("%-12s %-12s ", "unknown", "");
            }
            if (customer != NULL)
            {
                printf("%-12s %-12s ", customer->first_name, customer->last_name);
            }
            else
            {
                printf("%-12s %-12s ", "unknown", "");
            }
            printf("%02d.%02d.%04d %4d %10.2f  ",
                   current->start.day, current->start.month,
                   current->start.year, current->days,
                   current->total_cost);

//PAYMENT METHOD AND ITS DETAILS
            switch (current->payment.method)
            {
            case 'C':
                printf("Card %s\n", current->payment.details.card_number);
                break;
            case 'H':
                printf("Cash %.2f\n", current->payment.details.cash_given);
                break;
            default:
                printf("Unknown\n");
                break;
            }
        }
        current = current->next;
    }
//NO ACTIVE RENTALS; IF EMPTY LIST OR ALL CARS RETURNED
    if (active_count == 0)
    {
        printf("There are no active rentals.\n");
    }
}
/* Runs the rentals menu in a loop until the user chooses 0. Each choice
   calls the matching function. Returns the head of the rental list,
   because renting a car adds a new node at the front. */
Rental *run_rental_menu(Vehicle *fleet, int vehicle_count,
                        Customer *customers, int customer_count,
                        Rental *head)
{
    int choice;

//KEEP SHOWING THE MENU UNTIL THE USER CHOOSES 0
    do
    {
        choice = show_rental_menu();
        switch (choice)
        {
        case 1:
            head = rent_vehicle(fleet, vehicle_count, customers, customer_count, head);
            break;
        case 2:
            return_vehicle(fleet, vehicle_count, head);
            break;
        case 3:
            print_active_rentals(head, fleet, vehicle_count, customers, customer_count);
            break;
        case 0:
            break;
        default:
            printf("Error: unknown choice.\n");
            break;
        }
    } while (choice != 0);
    return head;
}
