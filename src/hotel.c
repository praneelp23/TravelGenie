#include "../include/hotel.h"

int load_hotels(const char *filename, Hotel hotels[], int max_hotels) {
    FILE *file = fopen(filename, "r");
    if (!file) {
        printf("Error: Could not open hotels database at '%s'\n", filename);
        return 0;
    }

    char line[256];
    int count = 0;

    // Read header line
    if (fgets(line, sizeof(line), file) == NULL) {
        fclose(file);
        return 0;
    }

    while (fgets(line, sizeof(line), file) && count < max_hotels) {
        line[strcspn(line, "\r\n")] = '\0';
        if (strlen(line) == 0) continue;

        // Destination,Hotel,Price,Rating
        char *dest = strtok(line, ",");
        char *hotel_name = strtok(NULL, ",");
        char *price_str = strtok(NULL, ",");
        char *rating_str = strtok(NULL, ",");

        if (dest && hotel_name && price_str && rating_str) {
            strncpy(hotels[count].destination, dest, sizeof(hotels[count].destination) - 1);
            hotels[count].destination[sizeof(hotels[count].destination) - 1] = '\0';

            strncpy(hotels[count].hotel_name, hotel_name, sizeof(hotels[count].hotel_name) - 1);
            hotels[count].hotel_name[sizeof(hotels[count].hotel_name) - 1] = '\0';

            hotels[count].price_per_day = atof(price_str);
            hotels[count].rating = atof(rating_str);
            count++;
        }
    }

    fclose(file);
    return count;
}

int get_hotels_for_destination(const char *destination, const Hotel hotels[], int num_hotels, Hotel dest_hotels[], int max_dest_hotels) {
    int count = 0;
    for (int i = 0; i < num_hotels; i++) {
        if (strcasecmp(hotels[i].destination, destination) == 0) {
            if (count < max_dest_hotels) {
                dest_hotels[count] = hotels[i];
                count++;
            }
        }
    }
    return count;
}

void print_hotels(const Hotel hotels[], int num_hotels) {
    printf("\n--- Available Hotels ---\n");
    if (num_hotels == 0) {
        printf("No hotels database found for this destination.\n");
        return;
    }
    for (int i = 0; i < num_hotels; i++) {
        printf("  %d. %s | Rating: %.1f/5.0 | Price: %.2f INR/day\n", 
               i + 1, 
               hotels[i].hotel_name, 
               hotels[i].rating, 
               hotels[i].price_per_day);
    }
}
