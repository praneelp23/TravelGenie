import random
import os

dest_file = "data/destinations.txt"
hotels_file = "data/hotels.txt"
transport_file = "data/transport.txt"
attractions_file = "data/attractions.txt"

# Ensure data directory exists
os.makedirs("data", exist_ok=True)

# Read destinations
destinations = []
if os.path.exists(dest_file):
    with open(dest_file, "r") as f:
        lines = f.readlines()
        header = lines[0]
        for line in lines[1:]:
            parts = line.strip().split(",")
            if len(parts) >= 3:
                dest = parts[0]
                state = parts[1]
                cat = parts[2]
                destinations.append((dest, cat))

print(f"Loaded {len(destinations)} destinations.")

# Templates for attractions based on category
attraction_templates = {
    "Nature": ["Scenic Lake", "Waterfalls Reserve", "Botanical Flower Gardens", "Green Forest Valley"],
    "Hill Station": ["Panoramic Peak Point", "Mist-Covered Valley", "Himalayan Viewpoint", "Pine Forest Trail"],
    "Beach": ["Golden Sand Beach", "Sunset Marine Walk", "Coastal Lighthouse", "Water Sports Harbor"],
    "Adventure": ["Mountain Trekking Base", "Zipline & Rock Climbing Arena", "River Rafting Camp", "Hanging Bridge Gorge"],
    "Spiritual": ["Ancient Temple Complex", "Sacred River Bathing Ghat", "Spiritual Meditation Ashram", "Historical Shrine"],
    "Wildlife": ["Elephant Reserve Sanctuary", "Tiger Safari Trail", "Bird Watching Wetland", "Wildlife Museum"],
    "Historical": ["Heritage Fort & Museum", "Ancient Royal Palace", "Archaeological Ruins", "War Memorial Hall"],
    "City": ["State Science Museum", "Central Shopping Boulevard", "Amusement Park Ride", "Lakeside Walking Promenade"],
    "Desert": ["Golden Sand Dunes Safari", "Camel Riding Camp", "Heritage Desert Village", "Sunset Oasis Observation Deck"]
}

# Generate Hotels
with open(hotels_file, "w") as f:
    f.write("Destination,Hotel,Price,Rating\n")
    for dest, cat in destinations:
        # Budget
        f.write(f"{dest},Hotel {dest} Residency,{random.randint(1200, 2200)},{round(random.uniform(3.4, 4.0), 1)}\n")
        # Mid-Range
        f.write(f"{dest},{dest} Grand Plaza,{random.randint(2800, 4800)},{round(random.uniform(4.0, 4.4), 1)}\n")
        # Luxury
        f.write(f"{dest},The Royal {dest} Resort & Spa,{random.randint(6000, 11000)},{round(random.uniform(4.5, 4.9), 1)}\n")

# Generate Transports
with open(transport_file, "w") as f:
    f.write("Destination,TransportType,Cost\n")
    for dest, cat in destinations:
        # Bus
        f.write(f"{dest},Interstate Bus,{random.randint(400, 1200)}\n")
        # Train
        f.write(f"{dest},Express Train Sleeper,{random.randint(800, 2000)}\n")
        # Luxury Private Taxi/Flight
        if cat in ["Beach", "Adventure", "Hill Station"] or random.choice([True, False]):
            f.write(f"{dest},Commercial Flight,{random.randint(4500, 9500)}\n")
        else:
            f.write(f"{dest},AC Private Cab,{random.randint(3000, 6000)}\n")

# Generate Attractions
with open(attractions_file, "w") as f:
    f.write("Destination,Attraction\n")
    for dest, cat in destinations:
        templates = attraction_templates.get(cat, ["Local Market", "City Viewpoint", "Nature Trails"])
        # Select 3 unique templates
        selected = random.sample(templates, min(3, len(templates)))
        for t in selected:
            f.write(f"{dest},{dest} {t}\n")

print("Generated sample database files successfully.")
