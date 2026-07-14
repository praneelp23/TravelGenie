import os
import urllib.request
import json
import random

# File paths
WEATHER_OUTPUT = "api/weather_output.txt"
os.makedirs("api", exist_ok=True)

# State to Capital City mapping for weather query
state_capitals = {
    "Jammu & Kashmir": "Srinagar",
    "Ladakh": "Leh",
    "Himachal Pradesh": "Shimla",
    "Uttarakhand": "Dehradun",
    "Punjab": "Amritsar",
    "Chandigarh": "Chandigarh",
    "Uttar Pradesh": "Lucknow",
    "Delhi": "New Delhi",
    "Rajasthan": "Jaipur",
    "Gujarat": "Ahmedabad",
    "Maharashtra": "Mumbai",
    "Goa": "Panaji",
    "Dadra & Nagar Haveli and Daman & Diu": "Daman",
    "Madhya Pradesh": "Bhopal",
    "Chhattisgarh": "Raipur",
    "West Bengal": "Kolkata",
    "Odisha": "Bhubaneswar",
    "Bihar": "Patna",
    "Jharkhand": "Ranchi",
    "Sikkim": "Gangtok",
    "Assam": "Guwahati",
    "Meghalaya": "Shillong",
    "Arunachal Pradesh": "Itanagar",
    "Nagaland": "Kohima",
    "Tripura": "Agartala",
    "Mizoram": "Aizawl",
    "Manipur": "Imphal",
    "Telangana": "Hyderabad",
    "Andhra Pradesh": "Vijayawada",
    "Karnataka": "Bengaluru",
    "Tamil Nadu": "Chennai",
    "Kerala": "Thiruvananthapuram",
    "Andaman & Nicobar Islands": "Port Blair",
    "Lakshadweep": "Kavaratti",
    "Puducherry": "Puducherry"
}

# Season-appropriate default mock weather (temp range, conditions)
mock_presets = {
    "Jammu & Kashmir": (12, 22, ["Clear", "Pleasant", "Partly Cloudy", "Rainy"]),
    "Ladakh": (5, 15, ["Clear", "Sunny", "Partly Cloudy"]),
    "Himachal Pradesh": (14, 24, ["Clear", "Pleasant", "Partly Cloudy", "Rainy"]),
    "Uttarakhand": (15, 26, ["Clear", "Pleasant", "Partly Cloudy", "Rainy"]),
    "Punjab": (28, 38, ["Sunny", "Clear", "Partly Cloudy"]),
    "Chandigarh": (28, 36, ["Sunny", "Clear", "Partly Cloudy"]),
    "Uttar Pradesh": (30, 39, ["Sunny", "Clear", "Partly Cloudy", "Rainy"]),
    "Delhi": (32, 40, ["Sunny", "Clear", "Partly Cloudy"]),
    "Rajasthan": (32, 41, ["Sunny", "Clear", "Partly Cloudy"]),
    "Gujarat": (30, 38, ["Sunny", "Clear", "Partly Cloudy"]),
    "Maharashtra": (26, 32, ["Rainy", "Drizzle", "Partly Cloudy"]),
    "Goa": (28, 32, ["Rainy", "Drizzle", "Pleasant"]),
    "Dadra & Nagar Haveli and Daman & Diu": (28, 32, ["Rainy", "Drizzle", "Partly Cloudy"]),
    "Madhya Pradesh": (28, 36, ["Sunny", "Clear", "Partly Cloudy", "Rainy"]),
    "Chhattisgarh": (28, 35, ["Sunny", "Clear", "Partly Cloudy", "Rainy"]),
    "West Bengal": (28, 34, ["Rainy", "Drizzle", "Partly Cloudy"]),
    "Odisha": (28, 34, ["Rainy", "Drizzle", "Partly Cloudy"]),
    "Bihar": (30, 37, ["Sunny", "Clear", "Partly Cloudy", "Rainy"]),
    "Jharkhand": (28, 35, ["Sunny", "Clear", "Partly Cloudy", "Rainy"]),
    "Sikkim": (12, 20, ["Clear", "Pleasant", "Partly Cloudy", "Rainy"]),
    "Assam": (24, 30, ["Rainy", "Drizzle", "Partly Cloudy"]),
    "Meghalaya": (18, 24, ["Rainy", "Drizzle", "Partly Cloudy"]),
    "Arunachal Pradesh": (18, 25, ["Rainy", "Drizzle", "Partly Cloudy"]),
    "Nagaland": (20, 26, ["Rainy", "Drizzle", "Partly Cloudy"]),
    "Tripura": (25, 30, ["Rainy", "Drizzle", "Partly Cloudy"]),
    "Mizoram": (20, 26, ["Rainy", "Drizzle", "Partly Cloudy"]),
    "Manipur": (22, 28, ["Rainy", "Drizzle", "Partly Cloudy"]),
    "Telangana": (30, 36, ["Sunny", "Clear", "Partly Cloudy"]),
    "Andhra Pradesh": (30, 37, ["Sunny", "Clear", "Partly Cloudy", "Rainy"]),
    "Karnataka": (22, 28, ["Pleasant", "Clear", "Partly Cloudy", "Rainy"]),
    "Tamil Nadu": (30, 36, ["Sunny", "Clear", "Partly Cloudy"]),
    "Kerala": (26, 30, ["Rainy", "Drizzle", "Pleasant"]),
    "Andaman & Nicobar Islands": (27, 31, ["Rainy", "Drizzle", "Partly Cloudy"]),
    "Lakshadweep": (28, 32, ["Pleasant", "Partly Cloudy", "Rainy"]),
    "Puducherry": (29, 33, ["Sunny", "Clear", "Partly Cloudy"])
}

api_key = os.environ.get("OPENWEATHER_API_KEY", "")

def fetch_real_weather(city, key):
    # Fetch from OpenWeather API
    url = f"https://api.openweathermap.org/data/2.5/weather?q={urllib.parse.quote(city)},IN&appid={key}&units=metric"
    try:
        req = urllib.request.Request(url, headers={'User-Agent': 'Mozilla/5.0'})
        with urllib.request.urlopen(req, timeout=3) as response:
            data = json.loads(response.read().decode())
            temp = data["main"]["temp"]
            condition = data["weather"][0]["main"]
            return temp, condition
    except Exception as e:
        # Silently fail, fallback will trigger
        return None

# Compile results
results = []
api_used = False

if api_key:
    print(f"API key found. Querying OpenWeather API...")
    for state, city in state_capitals.items():
        res = fetch_real_weather(city, api_key)
        if res:
            temp, condition = res
            results.append((state, round(temp, 1), condition))
            api_used = True
        else:
            # Fallback to mock for this specific city
            min_t, max_t, conds = mock_presets.get(state, (20, 30, ["Pleasant"]))
            results.append((state, round(random.uniform(min_t, max_t), 1), random.choice(conds)))
else:
    print("No OpenWeather API key found. Using mock weather data...")

if not api_used:
    # All mock data
    for state, (min_t, max_t, conds) in mock_presets.items():
        results.append((state, round(random.uniform(min_t, max_t), 1), random.choice(conds)))

# Write to file
with open(WEATHER_OUTPUT, "w") as f:
    f.write("State,Temp,Condition\n")
    for state, temp, cond in results:
        f.write(f"{state},{temp},{cond}\n")

print(f"Saved weather data for {len(results)} states/territories to {WEATHER_OUTPUT}.")
