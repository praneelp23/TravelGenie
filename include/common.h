#ifndef COMMON_H
#define COMMON_H

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>
#include <ctype.h>

int custom_strcasecmp(const char *s1, const char *s2);
#define strcasecmp custom_strcasecmp

#define MAX_DESTINATIONS 200
#define MAX_HOTELS 600
#define MAX_ATTRACTIONS 1000
#define MAX_TRANSPORTS 600
#define MAX_HISTORY 500
#define MAX_WEATHER_STATES 50

typedef enum {
    NATURE = 1,
    HILL_STATION,
    BEACH,
    ADVENTURE,
    SPIRITUAL,
    WILDLIFE,
    HISTORICAL,
    CITY,
    DESERT
} TripCategory;

// Structure definitions
typedef struct {
    char name[100];
    char state[100];
    char category_str[50];
    TripCategory category;
    double min_budget;
    int recommended_days;
    char best_season[50];
    bool family_friendly;
} Destination;

typedef struct {
    char destination[100];
    char hotel_name[100];
    double price_per_day;
    double rating;
} Hotel;

typedef struct {
    char destination[100];
    char attraction_name[150];
} Attraction;

typedef struct {
    char destination[100];
    char transport_type[50];
    double cost;
} Transport;

typedef struct {
    char username[100];
    char destination[100];
    char date[20];
} TripHistory;

typedef struct {
    char state[100];
    double temp;
    char condition[50];
} StateWeather;

typedef struct {
    char name[100]; // Renamed from username to name
    double budget;
    int days;
    TripCategory category;
    int travel_month;
    bool family_friendly;
} UserInput;

typedef struct {
    Destination dest;
    double score;
    double budget_score;
    double category_score;
    double weather_score;
    double season_score;
    double family_score;
} RecommendationResult;

// Helper function prototypes
const char* category_to_string(TripCategory cat);
TripCategory string_to_category(const char* str);
bool parse_season_match(const char* season_str, int month);
char* custom_strcasestr(const char *haystack, const char *needle);

#endif // COMMON_H
