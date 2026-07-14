#include "../include/history.h"
#include <time.h>

int load_history(const char *filename, TripHistory history[], int max_history) {
    FILE *file = fopen(filename, "r");
    if (!file) {
        // File might not exist yet, which is fine (first run).
        return 0;
    }

    char line[256];
    int count = 0;

    // Read header line if it exists
    if (fgets(line, sizeof(line), file) == NULL) {
        fclose(file);
        return 0;
    }

    while (fgets(line, sizeof(line), file) && count < max_history) {
        line[strcspn(line, "\r\n")] = '\0';
        if (strlen(line) == 0) continue;

        // User,Destination,Date
        char *user = strtok(line, ",");
        char *dest = strtok(NULL, ",");
        char *date_str = strtok(NULL, ",");

        if (user && dest && date_str) {
            strncpy(history[count].username, user, sizeof(history[count].username) - 1);
            history[count].username[sizeof(history[count].username) - 1] = '\0';

            strncpy(history[count].destination, dest, sizeof(history[count].destination) - 1);
            history[count].destination[sizeof(history[count].destination) - 1] = '\0';

            strncpy(history[count].date, date_str, sizeof(history[count].date) - 1);
            history[count].date[sizeof(history[count].date) - 1] = '\0';
            count++;
        }
    }

    fclose(file);
    return count;
}

bool save_trip(const char *filename, const char *username, const char *destination) {
    // If the file does not exist, we should write the header first
    bool write_header = false;
    FILE *check_file = fopen(filename, "r");
    if (!check_file) {
        write_header = true;
    } else {
        fclose(check_file);
    }

    FILE *file = fopen(filename, "a");
    if (!file) {
        printf("Error: Could not open history database for writing at '%s'\n", filename);
        return false;
    }

    if (write_header) {
        fprintf(file, "User,Destination,Date\n");
    }

    // Get current date
    time_t t = time(NULL);
    struct tm tm_info = *localtime(&t);
    char date_str[20];
    snprintf(date_str, sizeof(date_str), "%04d-%02d-%02d", 
             tm_info.tm_year + 1900, 
             tm_info.tm_mon + 1, 
             tm_info.tm_mday);

    fprintf(file, "%s,%s,%s\n", username, destination, date_str);
    fclose(file);
    return true;
}

void display_user_history(const char *username, const TripHistory history[], int num_history) {
    printf("\n==================================\n");
    printf("      TRIP HISTORY FOR: %s\n", username);
    printf("==================================\n");
    
    int match_count = 0;
    for (int i = 0; i < num_history; i++) {
        if (strcasecmp(history[i].username, username) == 0) {
            match_count++;
            printf("  %d. Destination: %-20s | Date: %s\n", match_count, history[i].destination, history[i].date);
        }
    }

    if (match_count == 0) {
        printf("No previous trips found for this user.\n");
    }
    printf("==================================\n");
}
