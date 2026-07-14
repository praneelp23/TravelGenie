#ifndef WEATHER_H
#define WEATHER_H

#include "common.h"

int load_weather(const char *filename, StateWeather weather_states[], int max_states);
int refresh_weather_data(void);
const StateWeather* get_weather_for_state(const char *state, const StateWeather weather_states[], int num_states);

#endif // WEATHER_H
