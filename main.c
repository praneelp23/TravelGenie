#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "include/common.h"
#include "include/user.h"
#include "include/destination.h"
#include "include/recommendation.h"
#include "include/hotel.h"
#include "include/transport.h"
#include "include/expense.h"
#include "include/itinerary.h"
#include "include/history.h"
#include "include/weather.h"

// Path definitions
#define DESTINATIONS_FILE "data/destinations.txt"
#define HOTELS_FILE       "data/hotels.txt"
#define TRANSPORT_FILE    "data/transport.txt"
#define ATTRACTIONS_FILE  "data/attractions.txt"
#define HISTORY_FILE      "data/trip_history.txt"
#define WEATHER_FILE      "api/weather_output.txt"



// Function to handle JSON CLI requests for Python server backend
static void handle_json_cli(const char *username, double budget, int days, int category_id, int travel_month, int family_friendly) {
    Destination dests[MAX_DESTINATIONS];
    StateWeather weather[MAX_WEATHER_STATES];
    Hotel hotels[MAX_HOTELS];
    Transport transports[MAX_TRANSPORTS];
    Attraction attractions[MAX_ATTRACTIONS];

    int num_dests = load_destinations(DESTINATIONS_FILE, dests, MAX_DESTINATIONS);
    int num_weather = load_weather(WEATHER_FILE, weather, MAX_WEATHER_STATES);
    int num_hotels = load_hotels(HOTELS_FILE, hotels, MAX_HOTELS);
    int num_transports = load_transports(TRANSPORT_FILE, transports, MAX_TRANSPORTS);
    int num_attractions = load_attractions(ATTRACTIONS_FILE, attractions, MAX_ATTRACTIONS);

    UserInput user;
    strncpy(user.name, username, sizeof(user.name) - 1);
    user.name[sizeof(user.name) - 1] = '\0';
    user.budget = budget;
    user.days = days;
    user.category = (TripCategory)category_id;
    user.travel_month = travel_month;
    user.family_friendly = (family_friendly == 1);

    RecommendationResult recs[MAX_DESTINATIONS];
    int num_recs = get_recommendations(&user, dests, num_dests, weather, num_weather, recs, MAX_DESTINATIONS);

    // Print JSON output
    printf("{\n");
    printf("  \"status\": \"%s\",\n", (num_recs > 0) ? "success" : "no_results");
    printf("  \"user\": {\n");
    printf("    \"name\": \"%s\",\n", user.name);
    printf("    \"budget\": %.2f,\n", user.budget);
    printf("    \"days\": %d,\n", user.days);
    printf("    \"category\": \"%s\",\n", category_to_string(user.category));
    printf("    \"travel_month\": %d,\n", user.travel_month);
    printf("    \"family_friendly\": %s\n", user.family_friendly ? "true" : "false");
    printf("  },\n");
    printf("  \"recommendations\": [\n");

    int limit = num_recs < 10 ? num_recs : 10;
    for (int i = 0; i < limit; i++) {
        const Destination *d = &recs[i].dest;
        const StateWeather *w = get_weather_for_state(d->state, weather, num_weather);

        printf("    {\n");
        printf("      \"destination\": \"%s\",\n", d->name);
        printf("      \"state\": \"%s\",\n", d->state);
        printf("      \"category\": \"%s\",\n", category_to_string(d->category));
        printf("      \"min_budget\": %.2f,\n", d->min_budget);
        printf("      \"recommended_days\": %d,\n", d->recommended_days);
        printf("      \"best_season\": \"%s\",\n", d->best_season);
        printf("      \"family_friendly\": %s,\n", d->family_friendly ? "true" : "false");
        printf("      \"score\": %.2f,\n", recs[i].score);
        printf("      \"breakdown\": {\n");
        printf("        \"category\": %.1f,\n", recs[i].category_score);
        printf("        \"budget\": %.1f,\n", recs[i].budget_score);
        printf("        \"weather\": %.1f,\n", recs[i].weather_score);
        printf("        \"season\": %.1f,\n", recs[i].season_score);
        printf("        \"family\": %.1f\n", recs[i].family_score);
        printf("      },\n");

        // Weather details
        printf("      \"weather\": {\n");
        if (w) {
            printf("        \"temp\": %.1f,\n", w->temp);
            printf("        \"condition\": \"%s\"\n", w->condition);
        } else {
            printf("        \"temp\": 0.0,\n");
            printf("        \"condition\": \"Unknown\"\n");
        }
        printf("      },\n");

        // Filters for hotels
        Hotel dest_hotels[10];
        int num_dest_hotels = get_hotels_for_destination(d->name, hotels, num_hotels, dest_hotels, 10);
        printf("      \"hotels\": [\n");
        for (int h = 0; h < num_dest_hotels; h++) {
            printf("        {\"name\": \"%s\", \"price\": %.2f, \"rating\": %.1f}%s\n",
                   dest_hotels[h].hotel_name, dest_hotels[h].price_per_day, dest_hotels[h].rating,
                   (h == num_dest_hotels - 1) ? "" : ",");
        }
        printf("      ],\n");

        // Filters for transports
        Transport dest_transports[10];
        int num_dest_transports = get_transports_for_destination(d->name, transports, num_transports, dest_transports, 10);
        printf("      \"transports\": [\n");
        for (int t = 0; t < num_dest_transports; t++) {
            printf("        {\"type\": \"%s\", \"cost\": %.2f}%s\n",
                   dest_transports[t].transport_type, dest_transports[t].cost,
                   (t == num_dest_transports - 1) ? "" : ",");
        }
        printf("      ],\n");

        // Filters for attractions
        Attraction dest_attrs[20];
        int num_dest_attrs = get_attractions_for_destination(d->name, attractions, num_attractions, dest_attrs, 20);
        printf("      \"attractions\": [\n");
        for (int a = 0; a < num_dest_attrs; a++) {
            printf("        \"%s\"%s\n", dest_attrs[a].attraction_name,
                   (a == num_dest_attrs - 1) ? "" : ",");
        }
        printf("      ]\n");

        printf("    }%s\n", (i == limit - 1) ? "" : ",");
    }
    printf("  ]\n");
    printf("}\n");

    // Save this trip to history for CLI mode automatically
    if (limit > 0) {
        save_trip(HISTORY_FILE, user.name, recs[0].dest.name);
    }
}

// Interactive Console Mode
static void run_console_menu() {
    Destination dests[MAX_DESTINATIONS];
    StateWeather weather[MAX_WEATHER_STATES];
    Hotel hotels[MAX_HOTELS];
    Transport transports[MAX_TRANSPORTS];
    Attraction attractions[MAX_ATTRACTIONS];
    TripHistory history[MAX_HISTORY];

    // Initial Database Load
    int num_dests = load_destinations(DESTINATIONS_FILE, dests, MAX_DESTINATIONS);
    int num_weather = load_weather(WEATHER_FILE, weather, MAX_WEATHER_STATES);
    int num_hotels = load_hotels(HOTELS_FILE, hotels, MAX_HOTELS);
    int num_transports = load_transports(TRANSPORT_FILE, transports, MAX_TRANSPORTS);
    int num_attractions = load_attractions(ATTRACTIONS_FILE, attractions, MAX_ATTRACTIONS);

    int choice = 0;
    while (true) {
        printf("\n==================================\n");
        printf("          TRAVELGENIE AI\n");
        printf("==================================\n");
        printf("  1. Plan a New Trip\n");
        printf("  2. View Previous Trips\n");
        printf("  3. Refresh Weather Info (Calls API)\n");
        printf("  4. Exit\n");
        printf("==================================\n");
        printf("Select an option: ");
        
        if (scanf("%d", &choice) != 1) {
            printf("Invalid input. Please enter a number.\n");
            // Clear input buffer
            int c;
            while ((c = getchar()) != '\n' && c != EOF);
            continue;
        }
        // Clear newline character
        getchar();

        if (choice == 4) {
            printf("\nThank you for using TravelGenie AI! Happy Travels!\n");
            break;
        }

        switch (choice) {
            case 1: {
                if (num_dests == 0) {
                    printf("Error: Destinations database is empty. Plan cannot run.\n");
                    break;
                }
                
                UserInput user;
                get_user_input(&user);
                print_user_input(&user);

                RecommendationResult recs[MAX_DESTINATIONS];
                int num_recs = get_recommendations(&user, dests, num_dests, weather, num_weather, recs, MAX_DESTINATIONS);
                
                print_recommendations(recs, num_recs);

                if (num_recs == 0) {
                    break;
                }

                printf("Select a destination index (1-%d) to plan details, or 0 to return to main menu: ", num_recs < 5 ? num_recs : 5);
                int dest_choice;
                if (scanf("%d", &dest_choice) != 1 || dest_choice < 0 || dest_choice > (num_recs < 5 ? num_recs : 5)) {
                    printf("Invalid input. Returning to menu.\n");
                    int c;
                    while ((c = getchar()) != '\n' && c != EOF);
                    break;
                }
                getchar(); // consume newline

                if (dest_choice == 0) {
                    break;
                }

                // Retrieve chosen destination
                Destination chosen_dest = recs[dest_choice - 1].dest;
                printf("\n>>> PLANNING TRIP TO: %s (%s) <<<\n", chosen_dest.name, chosen_dest.state);

                // Check Weather
                const StateWeather *w = get_weather_for_state(chosen_dest.state, weather, num_weather);
                if (w) {
                    printf("Current Weather in State %s: %.1f C, %s\n", chosen_dest.state, w->temp, w->condition);
                } else {
                    printf("Weather information not available for state %s.\n", chosen_dest.state);
                }

                // Hotels
                Hotel dest_hotels[10];
                int num_dest_hotels = get_hotels_for_destination(chosen_dest.name, hotels, num_hotels, dest_hotels, 10);
                print_hotels(dest_hotels, num_dest_hotels);
                
                int hotel_choice = 0;
                double hotel_cost_per_day = 0.0;
                char selected_hotel[100] = "None";
                if (num_dest_hotels > 0) {
                    printf("Choose a hotel (1-%d): ", num_dest_hotels);
                    if (scanf("%d", &hotel_choice) == 1 && hotel_choice >= 1 && hotel_choice <= num_dest_hotels) {
                        hotel_cost_per_day = dest_hotels[hotel_choice - 1].price_per_day;
                        strcpy(selected_hotel, dest_hotels[hotel_choice - 1].hotel_name);
                    } else {
                        printf("Invalid choice. Selecting budget option by default.\n");
                        hotel_cost_per_day = dest_hotels[0].price_per_day;
                        strcpy(selected_hotel, dest_hotels[0].hotel_name);
                    }
                    getchar(); // consume newline
                }

                // Transport
                Transport dest_transports[10];
                int num_dest_transports = get_transports_for_destination(chosen_dest.name, transports, num_transports, dest_transports, 10);
                print_transports(dest_transports, num_dest_transports);

                int transport_choice = 0;
                double transport_cost = 0.0;
                char selected_transport[100] = "None";
                if (num_dest_transports > 0) {
                    printf("Choose a transport mode (1-%d): ", num_dest_transports);
                    if (scanf("%d", &transport_choice) == 1 && transport_choice >= 1 && transport_choice <= num_dest_transports) {
                        transport_cost = dest_transports[transport_choice - 1].cost;
                        strcpy(selected_transport, dest_transports[transport_choice - 1].transport_type);
                    } else {
                        printf("Invalid choice. Selecting budget mode by default.\n");
                        transport_cost = dest_transports[0].cost;
                        strcpy(selected_transport, dest_transports[0].transport_type);
                    }
                    getchar(); // consume newline
                }

                // Expenses Estimation
                double food_act_cost = 0.0;
                estimate_expenses(user.days, transport_cost, hotel_cost_per_day, &food_act_cost);
                print_expense_breakdown(user.days, transport_cost, hotel_cost_per_day, food_act_cost, user.budget);

                // Itinerary Generation
                Attraction dest_attrs[20];
                int num_dest_attrs = get_attractions_for_destination(chosen_dest.name, attractions, num_attractions, dest_attrs, 20);
                generate_itinerary(chosen_dest.name, dest_attrs, num_dest_attrs, user.days);

                // Save Trip Confirmation
                printf("Would you like to save this trip to your history? (1 for Yes, 0 for No): ");
                int save_choice;
                if (scanf("%d", &save_choice) == 1 && save_choice == 1) {
                    save_trip(HISTORY_FILE, user.name, chosen_dest.name);
                    printf("Trip successfully saved!\n");
                }
                getchar(); // consume newline
                break;
            }
            case 2: {
                char username[100];
                printf("Enter your username to search trip history: ");
                if (fgets(username, sizeof(username), stdin) != NULL) {
                    username[strcspn(username, "\n")] = 0;
                }
                if (strlen(username) == 0) {
                    printf("Username cannot be empty.\n");
                    break;
                }
                int history_count = load_history(HISTORY_FILE, history, MAX_HISTORY);
                display_user_history(username, history, history_count);
                break;
            }
            case 3:
                refresh_weather_data();
                // Reload weather states
                num_weather = load_weather(WEATHER_FILE, weather, MAX_WEATHER_STATES);
                break;
            default:
                printf("Invalid choice. Please choose between 1 and 4.\n");
                break;
        }
    }
}

int main(int argc, char *argv[]) {
    // If command line arguments are passed for JSON recommendations, run JSON mode.
    if (argc >= 8 && strcmp(argv[1], "--recommend") == 0) {
        // Expected format: ./TravelGenie --recommend <name> <budget> <days> <category_id> <travel_month> <family_friendly>
        char *name = argv[2];
        double budget = atof(argv[3]);
        int days = atoi(argv[4]);
        int category_id = atoi(argv[5]);
        int travel_month = atoi(argv[6]);
        int family_friendly = atoi(argv[7]);

        handle_json_cli(name, budget, days, category_id, travel_month, family_friendly);
    } else {
        run_console_menu();
    }
    return 0;
}
