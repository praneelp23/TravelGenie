#include "../include/destination.h"

int load_destinations(const char *filename, Destination destinations[], int max_dest) {
    FILE *file = fopen(filename, "r");
    if (!file) {
        printf("Error: Could not open destinations database at '%s'\n", filename);
        return 0;
    }

    char line[512];
    int count = 0;

    // Read header line
    if (fgets(line, sizeof(line), file) == NULL) {
        fclose(file);
        return 0;
    }

    while (fgets(line, sizeof(line), file) && count < max_dest) {
        // Strip trailing newlines
        line[strcspn(line, "\r\n")] = '\0';
        if (strlen(line) == 0) continue;

        // Parse comma-separated fields:
        // Destination,State,Category,Budget,Days,BestSeason,FamilyFriendly
        char *dest_name = strtok(line, ",");
        char *state = strtok(NULL, ",");
        char *category = strtok(NULL, ",");
        char *budget_str = strtok(NULL, ",");
        char *days_str = strtok(NULL, ",");
        char *season = strtok(NULL, ",");
        char *family = strtok(NULL, ",");

        if (dest_name && state && category && budget_str && days_str && season && family) {
            // Trim leading/trailing spaces if any (here we rely on clean DB structure, but strncpy protects buffers)
            strncpy(destinations[count].name, dest_name, sizeof(destinations[count].name) - 1);
            destinations[count].name[sizeof(destinations[count].name) - 1] = '\0';
            
            strncpy(destinations[count].state, state, sizeof(destinations[count].state) - 1);
            destinations[count].state[sizeof(destinations[count].state) - 1] = '\0';
            
            strncpy(destinations[count].category_str, category, sizeof(destinations[count].category_str) - 1);
            destinations[count].category_str[sizeof(destinations[count].category_str) - 1] = '\0';
            
            destinations[count].category = string_to_category(category);
            destinations[count].min_budget = atof(budget_str);
            destinations[count].recommended_days = atoi(days_str);
            
            strncpy(destinations[count].best_season, season, sizeof(destinations[count].best_season) - 1);
            destinations[count].best_season[sizeof(destinations[count].best_season) - 1] = '\0';
            
            destinations[count].family_friendly = (strcasecmp(family, "Yes") == 0 || strcasecmp(family, "Yes ") == 0);
            
            count++;
        }
    }

    fclose(file);
    return count;
}

void print_destination(const Destination *dest) {
    printf("\n=== Destination Details ===\n");
    printf("Name            : %s\n", dest->name);
    printf("State           : %s\n", dest->state);
    printf("Category        : %s\n", category_to_string(dest->category));
    printf("Minimum Budget  : %.2f INR\n", dest->min_budget);
    printf("Recommended Days: %d\n", dest->recommended_days);
    printf("Best Season     : %s\n", dest->best_season);
    printf("Family Friendly : %s\n", dest->family_friendly ? "Yes" : "No");
    printf("===========================\n");
}
