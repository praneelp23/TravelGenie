#include "../include/weather.h"

int refresh_weather_data(void) {
    printf("Fetching current weather conditions via OpenWeather API...\n");
    // Call the Python script using system command
    int status = system("python api/weather_api.py");
    if (status != 0) {
        printf("Warning: Python weather script failed. Fallback mock weather will be used.\n");
    } else {
        printf("Weather data updated successfully.\n");
    }
    return status;
}

int load_weather(const char *filename, StateWeather weather_states[], int max_states) {
    FILE *file = fopen(filename, "r");
    if (!file) {
        // If file doesn't exist, try refreshing first
        printf("Weather file not found at %s. Refreshing weather data...\n", filename);
        refresh_weather_data();
        file = fopen(filename, "r");
        if (!file) {
            printf("Error: Could not open or create weather data file '%s'\n", filename);
            return 0;
        }
    }

    char line[256];
    int count = 0;

    // Read header line if it has one (e.g., State,Temp,Condition)
    if (fgets(line, sizeof(line), file) == NULL) {
        fclose(file);
        return 0;
    }
    
    // Check if the first line is header. If not, parse it (or reset if it is header).
    if (strstr(line, "State") == NULL) {
        // It's data, we need to parse it (but let's write our python script to write header, and we ignore it)
        rewind(file);
    }

    while (fgets(line, sizeof(line), file) && count < max_states) {
        line[strcspn(line, "\r\n")] = '\0';
        if (strlen(line) == 0) continue;

        char *state = strtok(line, ",");
        char *temp_str = strtok(NULL, ",");
        char *condition = strtok(NULL, ",");

        if (state && temp_str && condition) {
            strncpy(weather_states[count].state, state, sizeof(weather_states[count].state) - 1);
            weather_states[count].state[sizeof(weather_states[count].state) - 1] = '\0';
            
            weather_states[count].temp = atof(temp_str);
            
            strncpy(weather_states[count].condition, condition, sizeof(weather_states[count].condition) - 1);
            weather_states[count].condition[sizeof(weather_states[count].condition) - 1] = '\0';
            
            count++;
        }
    }

    fclose(file);
    return count;
}

const StateWeather* get_weather_for_state(const char *state, const StateWeather weather_states[], int num_states) {
    for (int i = 0; i < num_states; i++) {
        // Direct match
        if (strcasecmp(weather_states[i].state, state) == 0) {
            return &weather_states[i];
        }
    }
    
    // Fallback: check substring match (e.g., state in DB is "Jammu & Kashmir" but weather API returns for "Jammu and Kashmir")
    for (int i = 0; i < num_states; i++) {
        if (custom_strcasestr(state, weather_states[i].state) != NULL || 
            custom_strcasestr(weather_states[i].state, state) != NULL) {
            return &weather_states[i];
        }
    }
    
    return NULL; // Weather not found for this state
}
