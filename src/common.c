#include "../include/common.h"
#include <ctype.h>

const char* category_to_string(TripCategory cat) {
    switch (cat) {
        case NATURE: return "Nature";
        case HILL_STATION: return "Hill Station";
        case BEACH: return "Beach";
        case ADVENTURE: return "Adventure";
        case SPIRITUAL: return "Spiritual";
        case WILDLIFE: return "Wildlife";
        case HISTORICAL: return "Historical";
        case CITY: return "City";
        case DESERT: return "Desert";
        default: return "Unknown";
    }
}

TripCategory string_to_category(const char* str) {
    if (strcasecmp(str, "Nature") == 0) return NATURE;
    if (strcasecmp(str, "Hill Station") == 0) return HILL_STATION;
    if (strcasecmp(str, "Beach") == 0) return BEACH;
    if (strcasecmp(str, "Adventure") == 0) return ADVENTURE;
    if (strcasecmp(str, "Spiritual") == 0) return SPIRITUAL;
    if (strcasecmp(str, "Wildlife") == 0) return WILDLIFE;
    if (strcasecmp(str, "Historical") == 0) return HISTORICAL;
    if (strcasecmp(str, "City") == 0) return CITY;
    if (strcasecmp(str, "Desert") == 0) return DESERT;
    return NATURE; // Default fallback
}

// Converts month name to integer (1-12)
static int month_name_to_int(const char* name) {
    char lower_name[20];
    int i = 0;
    while (name[i] && i < 19) {
        lower_name[i] = tolower(name[i]);
        i++;
    }
    lower_name[i] = '\0';

    if (strstr(lower_name, "jan") != NULL) return 1;
    if (strstr(lower_name, "feb") != NULL) return 2;
    if (strstr(lower_name, "mar") != NULL) return 3;
    if (strstr(lower_name, "apr") != NULL) return 4;
    if (strstr(lower_name, "may") != NULL) return 5;
    if (strstr(lower_name, "jun") != NULL) return 6;
    if (strstr(lower_name, "jul") != NULL) return 7;
    if (strstr(lower_name, "aug") != NULL) return 8;
    if (strstr(lower_name, "sep") != NULL) return 9;
    if (strstr(lower_name, "oct") != NULL) return 10;
    if (strstr(lower_name, "nov") != NULL) return 11;
    if (strstr(lower_name, "dec") != NULL) return 12;
    return 0;
}

// Check if month is within start_month and end_month (handles wrapping, e.g., Oct-March)
static bool is_month_in_range(int start, int end, int target) {
    if (start <= 0 || end <= 0 || target <= 0 || target > 12) return false;
    if (start <= end) {
        return (target >= start && target <= end);
    } else {
        // Wrap around (e.g. Oct to Mar)
        return (target >= start || target <= end);
    }
}

bool parse_season_match(const char* season_str, int month) {
    if (season_str == NULL || strlen(season_str) == 0) return true;
    if (strcasecmp(season_str, "Year-Round") == 0 || strcasecmp(season_str, "All Year") == 0) {
        return true;
    }

    char temp[100];
    strncpy(temp, season_str, sizeof(temp));
    temp[sizeof(temp) - 1] = '\0';

    char *dash = strchr(temp, '-');
    if (dash == NULL) {
        // Single month
        int m = month_name_to_int(temp);
        return m == month;
    }

    *dash = '\0';
    char *start_str = temp;
    char *end_str = dash + 1;

    // Trim spaces
    while (*start_str && isspace(*start_str)) start_str++;
    char *end_ptr = start_str + strlen(start_str) - 1;
    while (end_ptr > start_str && isspace(*end_ptr)) {
        *end_ptr = '\0';
        end_ptr--;
    }

    while (*end_str && isspace(*end_str)) end_str++;
    end_ptr = end_str + strlen(end_str) - 1;
    while (end_ptr > end_str && isspace(*end_ptr)) {
        *end_ptr = '\0';
        end_ptr--;
    }

    int start_m = month_name_to_int(start_str);
    int end_m = month_name_to_int(end_str);

    return is_month_in_range(start_m, end_m, month);
}

char* custom_strcasestr(const char *haystack, const char *needle) {
    if (!haystack || !needle) return NULL;
    if (!*needle) return (char*)haystack;
    
    for (; *haystack; haystack++) {
        if (tolower((unsigned char)*haystack) == tolower((unsigned char)*needle)) {
            const char *h, *n;
            for (h = haystack, n = needle; *h && *n; h++, n++) {
                if (tolower((unsigned char)*h) != tolower((unsigned char)*n)) break;
            }
            if (!*n) return (char*)haystack;
        }
    }
    return NULL;
}

int custom_strcasecmp(const char *s1, const char *s2) {
    if (!s1 && !s2) return 0;
    if (!s1) return -1;
    if (!s2) return 1;
    
    while (*s1 && *s2) {
        int diff = tolower((unsigned char)*s1) - tolower((unsigned char)*s2);
        if (diff != 0) return diff;
        s1++;
        s2++;
    }
    return tolower((unsigned char)*s1) - tolower((unsigned char)*s2);
}
