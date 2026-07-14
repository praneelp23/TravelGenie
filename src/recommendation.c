#include "../include/recommendation.h"
#include "../include/weather.h"
#include <ctype.h>

// Comparator function to sort recommendations by score descending
static int compare_recommendations(const void *a, const void *b) {
    const RecommendationResult *r1 = (const RecommendationResult *)a;
    const RecommendationResult *r2 = (const RecommendationResult *)b;
    if (r1->score < r2->score) return 1;
    if (r1->score > r2->score) return -1;
    return 0;
}

int get_recommendations(const UserInput *user, 
                        const Destination destinations[], int num_dest, 
                        const StateWeather weather_states[], int num_weather,
                        RecommendationResult recommendations[], int max_rec) {
    int rec_count = 0;

    for (int i = 0; i < num_dest; i++) {
        const Destination *dest = &destinations[i];
        
        // 1. Budget Filter: Skip if minimum budget exceeds user's budget
        if (dest->min_budget > user->budget) {
            continue;
        }

        // 2. Family Friendly Filter: If user requires family friendly and destination is not, skip it
        if (user->family_friendly && !dest->family_friendly) {
            continue;
        }

        double category_score = 0.0;
        double budget_score = 0.0;
        double weather_score = 10.0; // Default neutral weather
        double season_score = 0.0;
        double family_score = 10.0;

        // A. Category Match (30 Points)
        if (dest->category == user->category) {
            category_score = 30.0;
        }

        // B. Budget Score (30 Points)
        // If within budget, score is scaled. Places closer to user budget get higher points
        // to encourage matching quality, but capped. Minimum points is 15.
        budget_score = 30.0 * (dest->min_budget / user->budget);
        if (budget_score < 15.0) {
            budget_score = 15.0;
        }

        // C. Weather Score (20 Points)
        const StateWeather *weather = get_weather_for_state(dest->state, weather_states, num_weather);
        if (weather != NULL) {
            char cond[50];
            // Lowercase comparison
            int j = 0;
            while (weather->condition[j]) {
                cond[j] = tolower(weather->condition[j]);
                j++;
            }
            cond[j] = '\0';

            if (strstr(cond, "clear") || strstr(cond, "sunny") || strstr(cond, "pleasant") || strstr(cond, "partly cloudy")) {
                weather_score = 20.0;
            } else if (strstr(cond, "rain") || strstr(cond, "drizzle") || strstr(cond, "snow")) {
                // Outdoor destinations suffer more from rain/snow
                if (dest->category == NATURE || dest->category == HILL_STATION || 
                    dest->category == BEACH || dest->category == ADVENTURE) {
                    weather_score = 5.0;
                } else {
                    weather_score = 12.0; // tolerable for City, Spiritual, Historical, etc.
                }
            } else if (strstr(cond, "storm") || strstr(cond, "thunderstorm") || 
                       weather->temp > 42.0 || weather->temp < -5.0) {
                weather_score = 0.0; // Unsafe weather condition
            } else {
                weather_score = 15.0; // Moderate/default weather
            }
        }

        // D. Season Match (10 Points)
        if (parse_season_match(dest->best_season, user->travel_month)) {
            season_score = 10.0;
        }

        // E. Family Score (10 Points)
        // Since we already filtered out non-family friendly if user is traveling with family:
        // if user is traveling with family, they match (10 pts). If user is not, they match anyway (10 pts).
        family_score = 10.0;

        double total_score = category_score + budget_score + weather_score + season_score + family_score;

        // Store result
        if (rec_count < max_rec) {
            recommendations[rec_count].dest = *dest;
            recommendations[rec_count].score = total_score;
            recommendations[rec_count].category_score = category_score;
            recommendations[rec_count].budget_score = budget_score;
            recommendations[rec_count].weather_score = weather_score;
            recommendations[rec_count].season_score = season_score;
            recommendations[rec_count].family_score = family_score;
            rec_count++;
        }
    }

    // Sort by score descending
    if (rec_count > 0) {
        qsort(recommendations, rec_count, sizeof(RecommendationResult), compare_recommendations);
    }

    return rec_count;
}

void print_recommendations(const RecommendationResult recommendations[], int num_rec) {
    printf("\n==================================\n");
    printf("     TOP RECOMMENDED DESTINATIONS\n");
    printf("==================================\n");
    if (num_rec == 0) {
        printf("No recommendations found matching your criteria.\n");
        printf("Try increasing your budget or changing preferences.\n");
        printf("==================================\n");
        return;
    }

    int limit = num_rec < 5 ? num_rec : 5;
    for (int i = 0; i < limit; i++) {
        printf("%d. %s, %s (Score: %.1f/100)\n", 
               i + 1, 
               recommendations[i].dest.name, 
               recommendations[i].dest.state, 
               recommendations[i].score);
        printf("   Category: %s | Min Budget: %.0f INR | Best Season: %s\n",
               category_to_string(recommendations[i].dest.category),
               recommendations[i].dest.min_budget,
               recommendations[i].dest.best_season);
        printf("   [Breakdown: Cat: %.0f, Budget: %.0f, Weather: %.0f, Season: %.0f]\n",
               recommendations[i].category_score,
               recommendations[i].budget_score,
               recommendations[i].weather_score,
               recommendations[i].season_score);
        printf("----------------------------------\n");
    }
}
