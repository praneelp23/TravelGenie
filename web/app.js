// State Management
let selectedCategoryId = 1;
let currentRecommendationsList = [];
let currentSelectedDestinationIdx = 0;
let userDays = 3;
let userBudget = 25000;

// Emojis for weather conditions
const weatherEmojis = {
    "clear": "☀️ Sunny",
    "sunny": "☀️ Sunny",
    "pleasant": "🌸 Pleasant",
    "cloudy": "☁️ Cloudy",
    "partly cloudy": "⛅ Partly Cloudy",
    "rainy": "🌧️ Rainy",
    "rain": "🌧️ Rainy",
    "drizzle": "🌧️ Drizzle",
    "snowy": "❄️ Snowy",
    "snow": "❄️ Snowy",
    "storm": "⛈️ Stormy",
    "thunderstorm": "⛈️ Stormy",
    "extreme hot": "🔥 Extreme Hot",
    "extreme cold": "🥶 Extreme Cold",
    "unknown": "🌡️ Weather Normal"
};

// Emojis for categories
const categoryNames = {
    1: "Nature 🌲",
    2: "Hill Station 🏔️",
    3: "Beach 🏖️",
    4: "Adventure 🧗",
    5: "Spiritual 🕉️",
    6: "Wildlife 🦁",
    7: "Historical 🏰",
    8: "City 🏙️",
    9: "Desert 🐪"
};

document.addEventListener("DOMContentLoaded", () => {
    initCategoryGrid();
    initBudgetSlider();
    initFormSubmit();
    initHistoryModal();
});

// Initialize category grid select events
function initCategoryGrid() {
    const grid = document.getElementById("category-grid");
    const cards = grid.querySelectorAll(".cat-card");
    cards.forEach(card => {
        card.addEventListener("click", () => {
            cards.forEach(c => c.classList.remove("active"));
            card.classList.add("active");
            selectedCategoryId = parseInt(card.getAttribute("data-id"));
        });
    });
}

// Initialize live budget value feedback
function initBudgetSlider() {
    const slider = document.getElementById("budget");
    const badge = document.getElementById("budget-val");
    
    slider.addEventListener("input", (e) => {
        userBudget = parseInt(e.target.value);
        badge.innerText = `₹${userBudget.toLocaleString('en-IN')}`;
    });
}

// Handle Form Submission
function initFormSubmit() {
    const form = document.getElementById("preferences-form");
    form.addEventListener("submit", (e) => {
        e.preventDefault();
        
        const username = document.getElementById("username").value;
        const days = parseInt(document.getElementById("days").value);
        const travelMonth = parseInt(document.getElementById("travel-month").value);
        const familyFriendly = document.getElementById("family-friendly").checked;
        
        userDays = days;

        // UI states
        document.getElementById("empty-state").classList.add("hidden");
        document.getElementById("results-content").classList.add("hidden");
        document.getElementById("loading-state").classList.remove("hidden");
        
        // Fetch recommendations from API
        fetch("/api/recommend", {
            method: "POST",
            headers: {
                "Content-Type": "application/json"
            },
            body: JSON.stringify({
                name: username,
                budget: userBudget,
                days: days,
                category: selectedCategoryId,
                travel_month: travelMonth,
                family_friendly: familyFriendly
            })
        })
        .then(response => {
            if (!response.ok) {
                throw new Error("Failed to process recommendation query.");
            }
            return response.json();
        })
        .then(data => {
            document.getElementById("loading-state").classList.add("hidden");
            if (data.status === "no_results" || !data.recommendations || data.recommendations.length === 0) {
                alert("No destinations found matching your criteria. Try increasing your budget or changing categories!");
                document.getElementById("empty-state").classList.remove("hidden");
                return;
            }
            
            currentRecommendationsList = data.recommendations;
            loadDestinationResult(0); // Load primary recommendation
            
            document.getElementById("results-content").classList.remove("hidden");
        })
        .catch(err => {
            document.getElementById("loading-state").classList.add("hidden");
            document.getElementById("empty-state").classList.remove("hidden");
            alert("Error running scoring binary: Make sure the project compiled correctly!");
            console.error(err);
        });
    });
}

// Load a specific recommendation from the list into the UI
function loadDestinationResult(idx) {
    currentSelectedDestinationIdx = idx;
    const item = currentRecommendationsList[idx];
    if (!item) return;

    // Banner Text
    document.getElementById("result-dest-name").innerText = item.destination;
    document.getElementById("result-dest-state").innerText = item.state;
    document.getElementById("result-dest-cat").innerText = item.category;
    document.getElementById("result-dest-days").innerText = `${userDays} Days`;
    document.getElementById("result-dest-family").innerText = item.family_friendly ? "Family-Friendly" : "Solo/Adventure Only";
    
    // Circular Match Score
    const score = Math.round(item.score);
    const scoreProgress = document.querySelector(".circular-progress");
    scoreProgress.style.background = `conic-gradient(#8b5cf6 0% ${score}%, rgba(255, 255, 255, 0.1) ${score}% 100%)`;
    document.getElementById("match-percentage").innerText = `${score}%`;

    // Weather Card
    const temp = item.weather.temp;
    const cond = item.weather.condition.toLowerCase();
    let condName = item.weather.condition;
    
    // Map condition string to styled emoji condition
    let emoji = "🌡️";
    for (const key in weatherEmojis) {
        if (cond.includes(key)) {
            emoji = weatherEmojis[key];
            break;
        }
    }
    document.getElementById("weather-temp").innerText = `${temp.toFixed(1)}°C`;
    document.getElementById("weather-status").innerText = emoji;

    // Hotels Populator
    const hotelSelect = document.getElementById("hotel-select");
    hotelSelect.innerHTML = "";
    if (item.hotels && item.hotels.length > 0) {
        item.hotels.forEach((h, hidx) => {
            const opt = document.createElement("option");
            opt.value = h.price;
            opt.innerText = `${h.name} (★${h.rating}) - ₹${h.price}/day`;
            if (hidx === 0) opt.selected = true; // select cheapest/first by default
            hotelSelect.appendChild(opt);
        });
    } else {
        const opt = document.createElement("option");
        opt.value = "0";
        opt.innerText = "No Hotels Available";
        hotelSelect.appendChild(opt);
    }
    
    // Transports Populator
    const transportSelect = document.getElementById("transport-select");
    transportSelect.innerHTML = "";
    if (item.transports && item.transports.length > 0) {
        item.transports.forEach((t, tidx) => {
            const opt = document.createElement("option");
            opt.value = t.cost;
            opt.innerText = `${t.type} - ₹${t.cost}`;
            if (tidx === 0) opt.selected = true;
            transportSelect.appendChild(opt);
        });
    } else {
        const opt = document.createElement("option");
        opt.value = "0";
        opt.innerText = "No Transport Available";
        transportSelect.appendChild(opt);
    }

    // Set Change Listeners for Hotels/Transports
    hotelSelect.onchange = calculateDynamicExpenses;
    transportSelect.onchange = calculateDynamicExpenses;
    
    // Calculate initial costs
    calculateDynamicExpenses();

    // Populate Itinerary Tabs & Contents
    populateItinerary(item.destination, item.attractions);

    // Populate Alternatives List (excl. current selection)
    populateAlternatives(idx);
}

// Calculate expenses dynamically on drop down switches
function calculateDynamicExpenses() {
    const hotelSelect = document.getElementById("hotel-select");
    const transportSelect = document.getElementById("transport-select");
    
    const hotelPrice = parseFloat(hotelSelect.value);
    const transportCost = parseFloat(transportSelect.value);
    
    const totalHotel = hotelPrice * userDays;
    const totalFoodAct = 1800 * userDays; // 1800 INR per day
    const totalEstimated = transportCost + totalHotel + totalFoodAct;
    const remaining = userBudget - totalEstimated;

    // Update UI numbers
    document.getElementById("cost-trans").innerText = `₹${transportCost.toLocaleString('en-IN')}`;
    document.getElementById("cost-hotel").innerText = `₹${totalHotel.toLocaleString('en-IN')}`;
    document.getElementById("cost-food").innerText = `₹${totalFoodAct.toLocaleString('en-IN')}`;
    document.getElementById("total-estimated-cost").innerText = `₹${totalEstimated.toLocaleString('en-IN')}`;
    
    const balEl = document.getElementById("remaining-balance");
    const badgeEl = document.getElementById("budget-status");
    
    if (remaining >= 0) {
        balEl.innerText = `₹${remaining.toLocaleString('en-IN')}`;
        balEl.style.color = "#34d399"; // Green
        badgeEl.className = "budget-badge-ok";
        badgeEl.innerText = "Within Budget";
    } else {
        balEl.innerText = `-₹${Math.abs(remaining).toLocaleString('en-IN')}`;
        balEl.style.color = "#fc8181"; // Red
        badgeEl.className = "budget-badge-warning";
        badgeEl.innerText = "Over Budget";
    }

    // Update cost segment widths
    const sum = transportCost + totalHotel + totalFoodAct;
    if (sum > 0) {
        const transPct = (transportCost / sum) * 100;
        const hotelPct = (totalHotel / sum) * 100;
        const foodPct = (totalFoodAct / sum) * 100;
        
        document.querySelector(".transport-bar").style.width = `${transPct}%`;
        document.querySelector(".hotel-bar").style.width = `${hotelPct}%`;
        document.querySelector(".food-bar").style.width = `${foodPct}%`;
    }
}

// Generate Day-wise tabs and itinerary timelines
function populateItinerary(destination, attractions) {
    const tabsContainer = document.getElementById("itinerary-tabs");
    const detailsContainer = document.getElementById("itinerary-details");
    
    tabsContainer.innerHTML = "";
    detailsContainer.innerHTML = "";

    // Generate tabs
    for (let d = 1; d <= userDays; d++) {
        const tabBtn = document.createElement("button");
        tabBtn.className = `tab-btn ${d === 1 ? 'active' : ''}`;
        tabBtn.innerText = `Day ${d}`;
        tabBtn.addEventListener("click", () => {
            tabsContainer.querySelectorAll(".tab-btn").forEach(b => b.classList.remove("active"));
            tabBtn.classList.add("active");
            showDayItinerary(d, attractions);
        });
        tabsContainer.appendChild(tabBtn);
    }

    // Show initial Day 1 Itinerary
    showDayItinerary(1, attractions);
}

// Render schedule for selected day index
function showDayItinerary(day, attractions) {
    const detailsContainer = document.getElementById("itinerary-details");
    detailsContainer.innerHTML = "";

    // Sequential indexing of attractions
    // E.g., Day 1: attractions 0, 1, 2. Day 2: attractions 3, 4, 5.
    const morningIdx = (day - 1) * 3 + 0;
    const afternoonIdx = (day - 1) * 3 + 1;
    const eveningIdx = (day - 1) * 3 + 2;

    const slots = [
        { 
            name: "Morning", 
            attr: attractions[morningIdx], 
            fallback: "Leisurely walk around town, local breakfast, and relaxation." 
        },
        { 
            name: "Afternoon", 
            attr: attractions[afternoonIdx], 
            fallback: "Lunch at a traditional local restaurant and local market shopping." 
        },
        { 
            name: "Evening", 
            attr: attractions[eveningIdx], 
            fallback: "Enjoy the sunset view and unwind at your hotel." 
        }
    ];

    slots.forEach(slot => {
        const slotEl = document.createElement("div");
        slotEl.className = "time-slot";
        
        const desc = slot.attr ? `Visit and explore the famous <b>${slot.attr}</b>.` : slot.fallback;
        
        slotEl.innerHTML = `
            <span class="slot-tag">[${slot.name}]</span>
            <span class="slot-desc">${desc}</span>
        `;
        detailsContainer.appendChild(slotEl);
    });
}

// Populates alternative destinations list
function populateAlternatives(selectedIdx) {
    const altList = document.getElementById("alternatives-list");
    altList.innerHTML = "";

    // Show top alternatives (up to 4 options, excluding current selection)
    let altCount = 0;
    currentRecommendationsList.forEach((item, idx) => {
        if (idx !== selectedIdx && altCount < 4) {
            altCount++;
            
            const altItem = document.createElement("div");
            altItem.className = "alt-item";
            altItem.innerHTML = `
                <div class="alt-info">
                    <span class="alt-name">${item.destination}</span>
                    <span class="alt-state-cat">${item.state} | ${item.category}</span>
                </div>
                <span class="alt-score">Match: ${Math.round(item.score)}%</span>
            `;
            
            altItem.addEventListener("click", () => {
                loadDestinationResult(idx);
            });
            altList.appendChild(altItem);
        }
    });

    if (altCount === 0) {
        altList.innerHTML = `<p style="font-size: 0.85rem; color: var(--text-muted); text-align: center;">No alternative matching destinations found.</p>`;
    }
}

// History modal controllers
function initHistoryModal() {
    const modal = document.getElementById("history-modal");
    const openBtn = document.getElementById("view-history-btn");
    const closeBtn = document.getElementById("close-history-btn");
    const tbody = document.getElementById("history-tbody");

    openBtn.addEventListener("click", () => {
        tbody.innerHTML = "<tr><td colspan='3' style='text-align: center;'>Loading archive logs...</td></tr>";
        modal.classList.add("active");

        fetch("/api/history")
            .then(res => res.json())
            .then(data => {
                tbody.innerHTML = "";
                if (data.length === 0) {
                    tbody.innerHTML = "<tr><td colspan='3' style='text-align: center;'>No history logs found. Plan a trip to save!</td></tr>";
                    return;
                }
                
                // Show latest records first
                data.reverse().forEach(row => {
                    const tr = document.createElement("tr");
                    tr.innerHTML = `
                        <td><b>${row.user}</b></td>
                        <td>✨ ${row.destination}</td>
                        <td><code>${row.date}</code></td>
                    `;
                    tbody.appendChild(tr);
                });
            })
            .catch(err => {
                tbody.innerHTML = "<tr><td colspan='3' style='text-align: center; color: var(--danger);'>Error retrieving history logs.</td></tr>";
                console.error(err);
            });
    });

    closeBtn.addEventListener("click", () => {
        modal.classList.remove("active");
    });

    // Close when clicking outside of modal
    modal.addEventListener("click", (e) => {
        if (e.target === modal) {
            modal.classList.remove("active");
        }
    });
}
