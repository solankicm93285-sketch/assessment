#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_BOOKINGS 200
#define DAYS 7
#define SLOTS 12
#define START_ID 101

#define OFF_PEAK_RATE 800.0
#define PEAK_RATE 1200.0
#define WEEKEND_SURCHARGE 200.0
#define DISCOUNT_RATE 0.10
#define CANCEL_FEE_RATE 0.20

#define DATA_FILE "bookings.txt"

typedef struct {
    int id;
    int day;          // 1 = Mon ... 7 = Sun
    int start_slot;   // 1 to 12
    int hours;        // 1 to 3
    char name[50];
    char phone[15];
    double amount;
    double discount;
    double payable;
    int active;       // 1 = Active, 0 = Cancelled
} Booking;

Booking bookings[MAX_BOOKINGS];
int booking_count = 0;
int board[DAYS + 1][SLOTS + 1]; // 0 = Free, >0 = Booking ID

const char *DAY_NAMES[] = {
    "", "Monday", "Tuesday", "Wednesday", "Thursday", "Friday", "Saturday", "Sunday"
};

const char *SHORT_DAYS[] = {
    "", "Mon", "Tue", "Wed", "Thu", "Fri", "Sat", "Sun"
};

const char *SLOT_TIMES[] = {
    "",
    "12-1 PM", "1-2 PM", "2-3 PM", "3-4 PM", "4-5 PM", "5-6 PM",
    "6-7 PM", "7-8 PM", "8-9 PM", "9-10 PM", "10-11 PM", "11 PM-12 AM"
};

// Function Prototypes
void clear_input_buffer(void);
int get_valid_int(const char *prompt, int min, int max, const char *err_msg);
void get_valid_phone(char *phone);
int is_valid_phone_str(const char *phone);
void load_bookings(void);
void save_and_exit(void);
void show_week_board(void);
void new_booking(void);
void cancel_booking(void);
void search_booking(void);
void day_report(void);

int main(void) {
    int choice;
    load_bookings();

    while (1) {
        printf("\n========================================\n");
        printf("      KICK & BAT TURF - BOOKING SYSTEM  \n");
        printf("========================================\n");
        printf("1. Week board\n");
        printf("2. New booking\n");
        printf("3. Cancel booking\n");
        printf("4. Search booking\n");
        printf("5. Day report\n");
        printf("6. Save & Exit\n");
        printf("----------------------------------------\n");

        choice = get_valid_int("Enter choice (1-6): ", 1, 6, "Menu choice must be 1 to 6.");

        switch (choice) {
            case 1:
                show_week_board();
                break;
            case 2:
                new_booking();
                break;
            case 3:
                cancel_booking();
                break;
            case 4:
                search_booking();
                break;
            case 5:
                day_report();
                break;
            case 6:
                save_and_exit();
                return 0;
        }
    }
    return 0;
}

void clear_input_buffer(void) {
    int c;
    while ((c = getchar()) != '\n' && c != EOF);
}

int get_valid_int(const char *prompt, int min, int max, const char *err_msg) {
    int val;
    char extra;
    while (1) {
        printf("%s", prompt);
        if (scanf("%d%c", &val, &extra) == 2 && extra == '\n') {
            if (val >= min && val <= max) {
                return val;
            }
        } else {
            clear_input_buffer();
        }
        printf("Invalid input: %s\n", err_msg);
    }
}

int is_valid_phone_str(const char *phone) {
    if (strlen(phone) != 10) return 0;
    for (int i = 0; i < 10; i++) {
        if (!isdigit((unsigned char)phone[i])) return 0;
    }
    return 1;
}

void get_valid_phone(char *phone) {
    char temp[100];
    while (1) {
        printf("Enter 10-digit phone: ");
        if (scanf("%99s", temp) == 1) {
            clear_input_buffer();
            if (is_valid_phone_str(temp)) {
                strcpy(phone, temp);
                return;
            }
        } else {
            clear_input_buffer();
        }
        printf("Invalid input: Phone must be exactly 10 digits (0-9).\n");
    }
}

void load_bookings(void) {
    for (int d = 1; d <= DAYS; d++) {
        for (int s = 1; s <= SLOTS; s++) {
            board[d][s] = 0;
        }
    }

    FILE *fp = fopen(DATA_FILE, "r");
    if (fp == NULL) {
        return;
    }

    Booking b;
    while (fscanf(fp, "%d %d %d %d %49s %14s %lf %lf %lf %d",
                  &b.id, &b.day, &b.start_slot, &b.hours,
                  b.name, b.phone, &b.amount, &b.discount, &b.payable, &b.active) == 10) {
        if (booking_count < MAX_BOOKINGS) {
            bookings[booking_count++] = b;
            if (b.active == 1) {
                for (int h = 0; h < b.hours; h++) {
                    if (b.day >= 1 && b.day <= DAYS && (b.start_slot + h) <= SLOTS) {
                        board[b.day][b.start_slot + h] = b.id;
                    }
                }
            }
        }
    }
    fclose(fp);
}

void show_week_board(void) {
    printf("\n--- WEEK BOARD (Mon - Sun | Slots 1 - 12) ---\n");
    printf("Slot | Time        |");
    for (int d = 1; d <= DAYS; d++) {
        printf(" %-4s|", SHORT_DAYS[d]);
    }
    printf("\n-----+-------------+-----+-----+-----+-----+-----+-----+-----+\n");

    for (int s = 1; s <= SLOTS; s++) {
        printf(" %2d  | %-11s |", s, SLOT_TIMES[s]);
        for (int d = 1; d <= DAYS; d++) {
            if (board[d][s] == 0) {
                printf(" --  |");
            } else {
                printf(" %-3d |", board[d][s]);
            }
        }
        printf("\n");
    }
}

void new_booking(void) {
    if (booking_count >= MAX_BOOKINGS) {
        printf("Booking limit reached.\n");
        return;
    }

    int day = get_valid_int("Enter day (1=Mon .. 7=Sun): ", 1, 7, "Day must be 1 to 7.");
    int start_slot = get_valid_int("Enter start slot (1-12): ", 1, 12, "Slot must be 1 to 12.");
    int hours = get_valid_int("Enter hours (1-3): ", 1, 3, "Hours must be 1 to 3.");

    char name[50];
    printf("Enter team/player name (no spaces): ");
    scanf("%49s", name);
    clear_input_buffer();

    char phone[15];
    get_valid_phone(phone);

    if (start_slot + hours - 1 > SLOTS) {
        printf("\nRejected: Booking ends after midnight (Slot 12 ends at 12 AM). No ID used.\n");
        return;
    }

    for (int h = 0; h < hours; h++) {
        int current_slot = start_slot + h;
        if (board[day][current_slot] != 0) {
            printf("\nRejected: %s slot %d is already booked (ID %d). No ID used.\n",
                   DAY_NAMES[day], current_slot, board[day][current_slot]);
            return;
        }
    }

    double amount = 0.0;
    int is_weekend = (day == 6 || day == 7);

    for (int h = 0; h < hours; h++) {
        int current_slot = start_slot + h;
        double hourly_rate = (current_slot <= 6) ? OFF_PEAK_RATE : PEAK_RATE;
        if (is_weekend) {
            hourly_rate += WEEKEND_SURCHARGE;
        }
        amount += hourly_rate;
    }

    double discount = (hours == 3) ? (amount * DISCOUNT_RATE) : 0.0;
    double payable = amount - discount;

    int new_id = START_ID + booking_count;
    Booking b;
    b.id = new_id;
    b.day = day;
    b.start_slot = start_slot;
    b.hours = hours;
    strcpy(b.name, name);
    strcpy(b.phone, phone);
    b.amount = amount;
    b.discount = discount;
    b.payable = payable;
    b.active = 1;

    bookings[booking_count++] = b;

    for (int h = 0; h < hours; h++) {
        board[day][start_slot + h] = new_id;
    }

    printf("\n============== BOOKING RECEIPT ==============\n");
    printf("Booking ID : %d\n", b.id);
    printf("Name       : %s\n", b.name);
    printf("Phone      : %s\n", b.phone);
    printf("Day        : %s\n", DAY_NAMES[b.day]);
    if (b.hours == 1) {
        printf("Slots      : %d (%s)\n", b.start_slot, SLOT_TIMES[b.start_slot]);
    } else {
        printf("Slots      : %d-%d (%d hrs)\n", b.start_slot, b.start_slot + b.hours - 1, b.hours);
    }
    printf("Amount     : Rs. %.2f\n", b.amount);
    printf("Discount   : Rs. %.2f\n", b.discount);
    printf("Payable    : Rs. %.2f\n", b.payable);
    printf("=============================================\n");
}

void cancel_booking(void) {
    int id = get_valid_int("Enter Booking ID to cancel: ", 101, 9999, "Enter a valid Booking ID (>= 101).");

    for (int i = 0; i < booking_count; i++) {
        if (bookings[i].id == id) {
            if (bookings[i].active == 0) {
                printf("Booking ID %d is already cancelled.\n", id);
                return;
            }

            for (int h = 0; h < bookings[i].hours; h++) {
                board[bookings[i].day][bookings[i].start_slot + h] = 0;
            }

            bookings[i].active = 0;
            double fee = bookings[i].payable * CANCEL_FEE_RATE;
            double refund = bookings[i].payable - fee;

            printf("\nBooking %d Cancelled!\n", id);
            printf("Cancellation Fee (20%%) : Rs. %.2f\n", fee);
            printf("Refund Amount (80%%)    : Rs. %.2f\n", refund);
            return;
        }
    }
    printf("Booking ID %d not found.\n", id);
}

void search_booking(void) {
    char query[50];
    printf("Enter Name or 10-digit Phone to search: ");
    scanf("%49s", query);
    clear_input_buffer();

    int found = 0;
    printf("\n--- SEARCH RESULTS ---\n");
    for (int i = 0; i < booking_count; i++) {
        if (bookings[i].active == 1) {
            if (strcmp(bookings[i].name, query) == 0 || strcmp(bookings[i].phone, query) == 0) {
                if (bookings[i].hours == 1) {
                    printf("ID: %d | Name: %s | Day: %s | Slot: %d | Payable: Rs. %.2f\n",
                           bookings[i].id, bookings[i].name, DAY_NAMES[bookings[i].day],
                           bookings[i].start_slot, bookings[i].payable);
                } else {
                    printf("ID: %d | Name: %s | Day: %s | Slots: %d-%d | Payable: Rs. %.2f\n",
                           bookings[i].id, bookings[i].name, DAY_NAMES[bookings[i].day],
                           bookings[i].start_slot, bookings[i].start_slot + bookings[i].hours - 1,
                           bookings[i].payable);
                }
                found = 1;
            }
        }
    }

    if (!found) {
        printf("No booking found\n");
    }
}

void day_report(void) {
    int day = get_valid_int("Enter day for report (1=Mon .. 7=Sun): ", 1, 7, "Day must be 1 to 7.");

    printf("\n--- DAY REPORT: %s ---\n", DAY_NAMES[day]);
    int total_hours = 0;
    double total_collection = 0.0;

    for (int s = 1; s <= SLOTS; s++) {
        int b_id = board[day][s];
        if (b_id != 0) {
            for (int i = 0; i < booking_count; i++) {
                if (bookings[i].id == b_id && bookings[i].active == 1) {
                    if (bookings[i].start_slot == s) {
                        if (bookings[i].hours == 1) {
                            printf("ID: %d | Name: %-12s | Slot: %d     | Payable: Rs. %.2f\n",
                                   bookings[i].id, bookings[i].name, bookings[i].start_slot, bookings[i].payable);
                        } else {
                            printf("ID: %d | Name: %-12s | Slots: %d-%d | Payable: Rs. %.2f\n",
                                   bookings[i].id, bookings[i].name, bookings[i].start_slot,
                                   bookings[i].start_slot + bookings[i].hours - 1, bookings[i].payable);
                        }
                        total_hours += bookings[i].hours;
                        total_collection += bookings[i].payable;
                    }
                    break;
                }
            }
        }
    }

    double occupancy = ((double)total_hours / SLOTS) * 100.0;
    printf("---------------------------------------------\n");
    printf("Booked Hours     : %d of %d (%.1f%%)\n", total_hours, SLOTS, occupancy);
    printf("Total Collection : Rs. %.2f\n", total_collection);
}

void save_and_exit(void) {
    FILE *fp = fopen(DATA_FILE, "w");
    if (fp == NULL) {
        printf("Error opening %s for writing!\n", DATA_FILE);
        return;
    }

    for (int i = 0; i < booking_count; i++) {
        fprintf(fp, "%d %d %d %d %s %s %.2f %.2f %.2f %d\n",
                bookings[i].id, bookings[i].day, bookings[i].start_slot, bookings[i].hours,
                bookings[i].name, bookings[i].phone, bookings[i].amount,
                bookings[i].discount, bookings[i].payable, bookings[i].active);
    }
    fclose(fp);
    printf("All bookings saved to %s. Exiting...\n", DATA_FILE);
}