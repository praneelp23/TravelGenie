#include "../include/user.h"

// Helper to flush input buffer
static void flush_input() {
    int c;
    while ((c = getchar()) != '\n' && c != EOF);
}

void get_user_input(UserInput *user) {
    printf("\n==================================\n");
    printf("         PLAN A NEW TRIP\n");
    printf("==================================\n");
    
    printf("Enter User Name: ");
    if (fgets(user->name, sizeof(user->name), stdin) != NULL) {
        // Strip newline character
        user->name[strcspn(user->name, "\n")] = 0;
    }
    
    // Trim spaces or assign guest if empty
    if (strlen(user->name) == 0) {
        strcpy(user->name, "Guest");
    }

    printf("Enter Budget (INR): ");
    while (scanf("%lf", &user->budget) != 1 || user->budget <= 0) {
        printf("Invalid input. Please enter a positive number for budget: ");
        flush_input();
    }
    
    printf("Enter Number of Days: ");
    while (scanf("%d", &user->days) != 1 || user->days <= 0) {
        printf("Invalid input. Please enter a positive integer for days: ");
        flush_input();
    }
    
    printf("\nSelect Trip Type:\n");
    printf("  1. Nature\n");
    printf("  2. Hill Station\n");
    printf("  3. Beach\n");
    printf("  4. Adventure\n");
    printf("  5. Spiritual\n");
    printf("  6. Wildlife\n");
    printf("  7. Historical\n");
    printf("  8. City\n");
    printf("  9. Desert\n");
    printf("Enter Choice (1-9): ");
    int choice;
    while (scanf("%d", &choice) != 1 || choice < 1 || choice > 9) {
        printf("Invalid choice. Enter a number between 1 and 9: ");
        flush_input();
    }
    user->category = (TripCategory)choice;
    
    printf("Enter Month of Travel (1-12): ");
    while (scanf("%d", &user->travel_month) != 1 || user->travel_month < 1 || user->travel_month > 12) {
        printf("Invalid input. Enter a month between 1 and 12: ");
        flush_input();
    }
    
    printf("Is this a family-friendly trip? (1 for Yes, 0 for No): ");
    int family_choice;
    while (scanf("%d", &family_choice) != 1 || (family_choice != 0 && family_choice != 1)) {
        printf("Invalid input. Enter 1 for Yes, 0 for No: ");
        flush_input();
    }
    user->family_friendly = (family_choice == 1);
    
    flush_input(); // Clear trailing newline
    printf("==================================\n");
}

void print_user_input(const UserInput *user) {
    printf("\n=== Travel Plan Requirements ===\n");
    printf("User Name       : %s\n", user->name);
    printf("Budget          : %.2f INR\n", user->budget);
    printf("Days            : %d\n", user->days);
    printf("Trip Category   : %s\n", category_to_string(user->category));
    printf("Travel Month    : %d\n", user->travel_month);
    printf("Family Friendly : %s\n", user->family_friendly ? "Yes" : "No");
    printf("================================\n");
}
