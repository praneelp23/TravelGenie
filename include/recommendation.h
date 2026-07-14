#ifndef RECOMMENDATION_H
#define RECOMMENDATION_H

#include "common.h"

int get_recommendations(const UserInput *user, 
                        const Destination destinations[], int num_dest, 
                        const StateWeather weather_states[], int num_weather,
                        RecommendationResult recommendations[], int max_rec);

void print_recommendations(const RecommendationResult recommendations[], int num_rec);

#endif // RECOMMENDATION_H
