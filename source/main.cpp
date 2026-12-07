#include <nds.h>
#include <stdio.h>
#include <string.h>

namespace PocketTerrarium {

constexpr int MAX_PLANTS = 99;
constexpr int MAX_SLOTS = 12;
constexpr int MAX_STAT = 100;
constexpr int MIN_STAT = 0;
constexpr int TICKS_PER_CYCLE = 60;
constexpr int TICKS_PER_DAY = 240;

enum class WeatherType : int {
    CLEAR = 0,
    MIST = 1,
    RAIN = 2,
    SUNNY = 3,
    BREEZE = 4,
    COUNT = 5
};

enum class SoilType : int {
    LOAM = 0,
    MOSSY = 1,
    SANDY = 2,
    RICH = 3,
    COUNT = 4
};

enum class SeasonType : int {
    SPRING = 0,
    SUMMER = 1,
    AUTUMN = 2,
    WINTER = 3,
    COUNT = 4
};

enum class PlantKind : int {
    FERN = 0,
    MOSS = 1,
    SUCCULENT = 2,
    BLOSSOM = 3,
    HERB = 4,
    IVY = 5,
    COUNT = 6
};

enum class ToolMode : int {
    WATER_CAN = 0,
    SEED_POUCH = 1,
    SUN_LENS = 2,
    PRUNER = 3,
    MIST_SPRAY = 4,
    SOIL_SCOOP = 5,
    COUNT = 6
};

struct PlantSlot {
    bool active;
    PlantKind kind;
    int ageDays;
    int health;
    int moistureNeed;
    int lightNeed;
    int growthPoints;
    int blooms;
};

struct TerrariumState {
    int plants;
    int water;
    int sunlight;
    int growth;
    int day;
    int ticks;
    int humidity;
    int temperature;
    int soilQuality;
    int score;
    int harvested;
    int pruned;
    int selectedSlot;
    WeatherType weather;
    SoilType soil;
    SeasonType season;
    ToolMode tool;
    PlantSlot slots[MAX_SLOTS];
    char lastAction[29];
};

static int clampInt(int value, int low, int high) {
    if (value < low) return low;
    if (value > high) return high;
    return value;
}

static int wrapIndex(int idx, int count) {
    if (count <= 0) return 0;
    int mod = idx % count;
    if (mod < 0) mod += count;
    return mod;
}

static void setStatusMsg(TerrariumState &st, const char *msg) {
    snprintf(st.lastAction, sizeof(st.lastAction), "%-28s", msg);
}

static const char *getWeatherName(WeatherType w) {
    switch (w) {
        case WeatherType::CLEAR:  return "CLEAR ";
        case WeatherType::MIST:   return "MIST  ";
        case WeatherType::RAIN:   return "RAIN  ";
        case WeatherType::SUNNY:  return "SUNNY ";
        case WeatherType::BREEZE: return "BREEZE";
        default:                  return "CLEAR ";
    }
}

static const char *getSoilName(SoilType s) {
    switch (s) {
        case SoilType::LOAM:  return "LOAM ";
        case SoilType::MOSSY: return "MOSSY";
        case SoilType::SANDY: return "SANDY";
        case SoilType::RICH:  return "RICH ";
        default:              return "LOAM ";
    }
}

static const char *getSeasonName(SeasonType s) {
    switch (s) {
        case SeasonType::SPRING: return "SPRING";
        case SeasonType::SUMMER: return "SUMMER";
        case SeasonType::AUTUMN: return "AUTUMN";
        case SeasonType::WINTER: return "WINTER";
        default:                 return "SPRING";
    }
}

static const char *getPlantKindName(PlantKind k) {
    switch (k) {
        case PlantKind::FERN:      return "FERN    ";
        case PlantKind::MOSS:      return "MOSS    ";
        case PlantKind::SUCCULENT: return "SUCCULNT";
        case PlantKind::BLOSSOM:   return "BLOSSOM ";
        case PlantKind::HERB:      return "HERB    ";
        case PlantKind::IVY:       return "IVY     ";
        default:                   return "FERN    ";
    }
}

static const char *getToolName(ToolMode t) {
    switch (t) {
        case ToolMode::WATER_CAN:  return "WATER CAN ";
        case ToolMode::SEED_POUCH: return "SEED POUCH";
        case ToolMode::SUN_LENS:   return "SUN LENS  ";
        case ToolMode::PRUNER:     return "PRUNER    ";
        case ToolMode::MIST_SPRAY: return "MIST SPRAY";
        case ToolMode::SOIL_SCOOP: return "SOIL SCOOP";
        default:                   return "WATER CAN ";
    }
}

static const char *getStageName(const TerrariumState &st) {
    if (st.plants <= 0) return "EMPTY POT ";
    if (st.growth < 20) return "SEEDLING  ";
    if (st.growth < 45) return "SPROUT    ";
    if (st.growth < 70) return "LEAFY     ";
    if (st.growth < 90) return "BLOOMING  ";
    return "FLOURISH  ";
}

static const char *getHealthRating(const TerrariumState &st) {
    int avg = (st.water + st.sunlight + st.soilQuality + st.humidity) / 4;
    if (avg >= 80) return "THRIVING  ";
    if (avg >= 55) return "STABLE    ";
    if (avg >= 30) return "THIRSTY   ";
    return "CRITICAL  ";
}

static void initPlantSlot(PlantSlot &slot, bool active, PlantKind kind) {
    slot.active = active;
    slot.kind = kind;
    slot.ageDays = active ? 1 : 0;
    slot.health = active ? 85 : 0;
    slot.growthPoints = active ? 15 : 0;
    slot.blooms = 0;

    switch (kind) {
        case PlantKind::FERN:
            slot.moistureNeed = 75;
            slot.lightNeed = 50;
            break;
        case PlantKind::MOSS:
            slot.moistureNeed = 85;
            slot.lightNeed = 35;
            break;
        case PlantKind::SUCCULENT:
            slot.moistureNeed = 35;
            slot.lightNeed = 85;
            break;
        case PlantKind::BLOSSOM:
            slot.moistureNeed = 65;
            slot.lightNeed = 75;
            break;
        case PlantKind::HERB:
            slot.moistureNeed = 60;
            slot.lightNeed = 65;
            break;
        case PlantKind::IVY:
            slot.moistureNeed = 70;
            slot.lightNeed = 45;
            break;
        default:
            slot.moistureNeed = 65;
            slot.lightNeed = 60;
            break;
    }
}

static void syncPlantCountFromSlots(TerrariumState &st) {
    int count = 0;
    for (int i = 0; i < MAX_SLOTS; i++) {
        if (st.slots[i].active) {
            count++;
        }
    }
    st.plants = clampInt(count, MIN_STAT, MAX_PLANTS);
}

static void clampState(TerrariumState &st) {
    st.plants = clampInt(st.plants, MIN_STAT, MAX_PLANTS);
    st.water = clampInt(st.water, MIN_STAT, MAX_STAT);
    st.sunlight = clampInt(st.sunlight, MIN_STAT, MAX_STAT);
    st.growth = clampInt(st.growth, MIN_STAT, MAX_STAT);
    st.humidity = clampInt(st.humidity, MIN_STAT, MAX_STAT);
    st.soilQuality = clampInt(st.soilQuality, MIN_STAT, MAX_STAT);
    st.temperature = clampInt(st.temperature, 5, 42);
    if (st.day < 1) st.day = 1;
    if (st.ticks < 0) st.ticks = 0;
    if (st.score < 0) st.score = 0;
    if (st.harvested < 0) st.harvested = 0;
    if (st.pruned < 0) st.pruned = 0;
    st.selectedSlot = wrapIndex(st.selectedSlot, MAX_SLOTS);

    for (int i = 0; i < MAX_SLOTS; i++) {
        st.slots[i].health = clampInt(st.slots[i].health, MIN_STAT, MAX_STAT);
        st.slots[i].growthPoints = clampInt(st.slots[i].growthPoints, MIN_STAT, MAX_STAT);
        if (st.slots[i].ageDays < 0) st.slots[i].ageDays = 0;
        if (st.slots[i].blooms < 0) st.slots[i].blooms = 0;
    }
}

static void resetState(TerrariumState &st) {
    st.water = 80;
    st.sunlight = 75;
    st.growth = 10;
    st.day = 1;
    st.ticks = 0;
    st.humidity = 70;
    st.temperature = 24;
    st.soilQuality = 75;
    st.score = 0;
    st.harvested = 0;
    st.pruned = 0;
    st.selectedSlot = 0;
    st.weather = WeatherType::CLEAR;
    st.soil = SoilType::LOAM;
    st.season = SeasonType::SPRING;
    st.tool = ToolMode::WATER_CAN;

    for (int i = 0; i < MAX_SLOTS; i++) {
        if (i == 0) {
            initPlantSlot(st.slots[i], true, PlantKind::FERN);
        } else if (i == 1) {
            initPlantSlot(st.slots[i], true, PlantKind::MOSS);
        } else {
            initPlantSlot(st.slots[i], false, static_cast<PlantKind>(i % static_cast<int>(PlantKind::COUNT)));
        }
    }
    syncPlantCountFromSlots(st);
    setStatusMsg(st, "Terrarium reset - Day 1");
    clampState(st);
}

static void applyWaterAction(TerrariumState &st) {
    st.water += 20;
    st.humidity += 8;
    st.growth += 6;
    st.score += 5;

    PlantSlot &slot = st.slots[st.selectedSlot];
    if (slot.active) {
        int diff = slot.moistureNeed - st.water;
        if (diff < 0) diff = -diff;
        slot.health += (diff < 25) ? 8 : 3;
        slot.growthPoints += 7;
    }
    setStatusMsg(st, "Watered terrarium");
    clampState(st);
}

static void applyMistAction(TerrariumState &st) {
    st.water += 8;
    st.humidity += 18;
    st.temperature -= 1;
    st.growth += 3;
    st.score += 4;

    for (int i = 0; i < MAX_SLOTS; i++) {
        if (st.slots[i].active) {
            st.slots[i].health += 4;
            st.slots[i].growthPoints += 3;
        }
    }
    setStatusMsg(st, "Sprayed fine mist");
    clampState(st);
}

static void applyPlantSeedAction(TerrariumState &st) {
    if (st.water < 10) {
        setStatusMsg(st, "Need >=10 water to plant");
        return;
    }

    int targetIdx = -1;
    if (!st.slots[st.selectedSlot].active) {
        targetIdx = st.selectedSlot;
    } else {
        for (int offset = 1; offset < MAX_SLOTS; offset++) {
            int idx = (st.selectedSlot + offset) % MAX_SLOTS;
            if (!st.slots[idx].active) {
                targetIdx = idx;
                st.selectedSlot = idx;
                break;
            }
        }
    }

    if (targetIdx >= 0) {
        PlantKind kind = static_cast<PlantKind>((st.day + targetIdx) % static_cast<int>(PlantKind::COUNT));
        initPlantSlot(st.slots[targetIdx], true, kind);
        st.water -= 10;
        st.growth += 4;
        st.score += 15;
        syncPlantCountFromSlots(st);
        setStatusMsg(st, "Planted seed in slot");
    } else {
        st.plants += 1;
        st.water -= 10;
        st.growth += 4;
        st.score += 10;
        setStatusMsg(st, "Bonus sprout added");
    }
    clampState(st);
}

static void applySunAction(TerrariumState &st, int delta) {
    st.sunlight += delta;
    st.temperature += (delta > 0) ? 2 : -2;
    st.humidity -= (delta > 0) ? 4 : -2;
    if (delta > 0) {
        st.score += 2;
        setStatusMsg(st, "Focused sunlight (+)");
    } else {
        setStatusMsg(st, "Shaded sunlight (-)");
    }
    clampState(st);
}

static void applySoilAction(TerrariumState &st) {
    if (st.soil == SoilType::LOAM) {
        st.soil = SoilType::MOSSY;
        st.soilQuality += 8;
        st.humidity += 6;
    } else if (st.soil == SoilType::MOSSY) {
        st.soil = SoilType::RICH;
        st.soilQuality += 12;
        st.growth += 4;
    } else if (st.soil == SoilType::RICH) {
        st.soil = SoilType::SANDY;
        st.soilQuality += 3;
        st.humidity -= 8;
    } else {
        st.soil = SoilType::LOAM;
        st.soilQuality += 6;
        st.humidity += 4;
    }
    st.score += 6;
    setStatusMsg(st, "Adjusted soil blend");
    clampState(st);
}

static void applyPruneOrHarvestAction(TerrariumState &st) {
    PlantSlot &slot = st.slots[st.selectedSlot];
    if (slot.active) {
        if (slot.growthPoints >= 80 || slot.blooms > 0) {
            st.harvested += 1;
            st.score += 25;
            slot.growthPoints = 20;
            slot.blooms = 0;
            slot.health += 10;
            setStatusMsg(st, "Harvested blooms (+25)");
        } else if (slot.health < 50) {
            st.pruned += 1;
            st.score += 8;
            slot.health += 20;
            slot.growthPoints += 5;
            setStatusMsg(st, "Pruned weak leaves");
        } else {
            st.pruned += 1;
            st.score += 5;
            slot.growthPoints += 8;
            setStatusMsg(st, "Trimmed plant shape");
        }
    } else {
        st.pruned += 1;
        st.soilQuality += 3;
        setStatusMsg(st, "Aerated empty slot");
    }
    clampState(st);
}

static void cycleTool(TerrariumState &st, int dir) {
    int next = wrapIndex(static_cast<int>(st.tool) + dir, static_cast<int>(ToolMode::COUNT));
    st.tool = static_cast<ToolMode>(next);
    setStatusMsg(st, "Switched active tool");
}

static void useSelectedTool(TerrariumState &st) {
    switch (st.tool) {
        case ToolMode::WATER_CAN:
            applyWaterAction(st);
            break;
        case ToolMode::SEED_POUCH:
            applyPlantSeedAction(st);
            break;
        case ToolMode::SUN_LENS:
            applySunAction(st, 10);
            break;
        case ToolMode::PRUNER:
            applyPruneOrHarvestAction(st);
            break;
        case ToolMode::MIST_SPRAY:
            applyMistAction(st);
            break;
        case ToolMode::SOIL_SCOOP:
            applySoilAction(st);
            break;
        default:
            applyWaterAction(st);
            break;
    }
}

static void advanceWeather(TerrariumState &st) {
    int nextW = wrapIndex(static_cast<int>(st.weather) + 1, static_cast<int>(WeatherType::COUNT));
    st.weather = static_cast<WeatherType>(nextW);

    switch (st.weather) {
        case WeatherType::RAIN:
            st.water += 12;
            st.humidity += 15;
            st.sunlight -= 10;
            st.temperature -= 2;
            break;
        case WeatherType::MIST:
            st.water += 5;
            st.humidity += 12;
            st.sunlight -= 5;
            break;
        case WeatherType::SUNNY:
            st.sunlight += 15;
            st.temperature += 3;
            st.water -= 6;
            st.humidity -= 6;
            break;
        case WeatherType::BREEZE:
            st.humidity -= 5;
            st.temperature -= 1;
            st.sunlight += 3;
            break;
        case WeatherType::CLEAR:
        default:
            st.sunlight += 5;
            break;
    }
    clampState(st);
}

static void advanceDay(TerrariumState &st) {
    st.day += 1;
    int seasonIdx = ((st.day - 1) / 7) % static_cast<int>(SeasonType::COUNT);
    st.season = static_cast<SeasonType>(seasonIdx);

    advanceWeather(st);

    int activeTotal = 0;
    int growthSum = 0;
    for (int i = 0; i < MAX_SLOTS; i++) {
        if (st.slots[i].active) {
            st.slots[i].ageDays += 1;
            int wDelta = st.water - st.slots[i].moistureNeed;
            if (wDelta < 0) wDelta = -wDelta;
            int lDelta = st.sunlight - st.slots[i].lightNeed;
            if (lDelta < 0) lDelta = -lDelta;

            if (wDelta <= 30 && lDelta <= 30) {
                st.slots[i].growthPoints += 12;
                st.slots[i].health += 5;
                if (st.slots[i].growthPoints >= 75) {
                    st.slots[i].blooms += 1;
                }
            } else {
                st.slots[i].growthPoints += 3;
                st.slots[i].health -= 6;
            }
            activeTotal++;
            growthSum += st.slots[i].growthPoints;
        }
    }

    if (activeTotal > 0) {
        int avgSlotGrowth = growthSum / activeTotal;
        st.growth = (st.growth + avgSlotGrowth) / 2;
        st.score += activeTotal * 3;
    }

    setStatusMsg(st, "New day dawned");
    clampState(st);
}

static void stepSimulationTick(TerrariumState &st) {
    st.ticks++;
    if (st.ticks % TICKS_PER_CYCLE == 0) {
        if (st.plants > 0) {
            bool goodEnv = (st.water > 15 && st.sunlight > 15 && st.soilQuality > 10);
            int delta = goodEnv ? 3 : -2;
            if (st.season == SeasonType::SPRING || st.season == SeasonType::SUMMER) {
                delta += 1;
            } else if (st.season == SeasonType::WINTER && delta > 0) {
                delta -= 1;
            }

            st.growth += delta;
            int waterDrain = (st.plants > 3) ? 4 : 2;
            if (st.season == SeasonType::SUMMER) {
                waterDrain += 1;
            }
            st.water -= waterDrain;
            if (goodEnv) {
                st.score += 1;
            }
        }

        if (st.ticks % TICKS_PER_DAY == 0) {
            advanceDay(st);
        }
    }
    clampState(st);
}

static void handleInput(TerrariumState &st, u32 down) {
    if (down & KEY_A) {
        applyWaterAction(st);
    }
    if (down & KEY_B) {
        applyPlantSeedAction(st);
    }
    if (down & KEY_X) {
        useSelectedTool(st);
    }
    if (down & KEY_Y) {
        cycleTool(st, 1);
    }
    if (down & KEY_L) {
        st.selectedSlot = wrapIndex(st.selectedSlot - 1, MAX_SLOTS);
    }
    if (down & KEY_R) {
        st.selectedSlot = wrapIndex(st.selectedSlot + 1, MAX_SLOTS);
    }
    if (down & KEY_UP) {
        applySunAction(st, 10);
    }
    if (down & KEY_DOWN) {
        applySunAction(st, -10);
    }
    if (down & KEY_LEFT) {
        cycleTool(st, -1);
    }
    if (down & KEY_RIGHT) {
        cycleTool(st, 1);
    }
    if (down & KEY_SELECT) {
        applySoilAction(st);
    }
    if (down & KEY_START) {
        resetState(st);
    }
}

// Hàm in chuẩn tại tọa độ cột (1..32), hàng (1..24) trên console libnds
static void printAt(int col, int row, const char *text) {
    iprintf("\x1b[%d;%dH%-31.31s", row, col, text);
}

static void renderTerrariumScreen(const TerrariumState &st) {
    char line[33];

    printAt(1, 1, "=== POCKET TERRARIUM ===");

    snprintf(line, sizeof(line), "D:%-3d %-6s %-6s",
             st.day, getSeasonName(st.season), getWeatherName(st.weather));
    printAt(1, 3, line);

    snprintf(line, sizeof(line), "%-10s %-10s",
             getStageName(st), getHealthRating(st));
    printAt(1, 4, line);

    snprintf(line, sizeof(line), "Plt:%-2d Grw:%-3d%% Sc:%-5d",
             st.plants, st.growth, st.score);
    printAt(1, 6, line);

    snprintf(line, sizeof(line), "Wtr:%-3d%% Sun:%-3d%% Sol:%-3d%%",
             st.water, st.sunlight, st.soilQuality);
    printAt(1, 7, line);

    snprintf(line, sizeof(line), "Tmp:%-2dC Hum:%-3d%% %-5s",
             st.temperature, st.humidity, getSoilName(st.soil));
    printAt(1, 8, line);

    snprintf(line, sizeof(line), "Tool:%-10s Pod:%-2d/%-2d",
             getToolName(st.tool), st.selectedSlot + 1, MAX_SLOTS);
    printAt(1, 10, line);

    const PlantSlot &cur = st.slots[st.selectedSlot];
    if (cur.active) {
        snprintf(line, sizeof(line), "%-8s HP:%-3d%% GP:%-3d%%",
                 getPlantKindName(cur.kind), cur.health, cur.growthPoints);
        printAt(1, 11, line);

        snprintf(line, sizeof(line), "Age:%-2dd Blm:%-2d Nw:%-2d%%",
                 cur.ageDays, cur.blooms, cur.moistureNeed);
        printAt(1, 12, line);
    } else {
        printAt(1, 11, "Pod: [EMPTY SLOT]");
        printAt(1, 12, "Press B or X to plant seed");
    }

    snprintf(line, sizeof(line), "Harv:%-2d Prun:%-2d Tk:%-6d",
             st.harvested, st.pruned, st.ticks);
    printAt(1, 14, line);

    printAt(1, 16, st.lastAction);
    printAt(1, 18, "A:Water B:Seed X:Use Y:Tool");
    printAt(1, 19, "L/R:Pod  UP/DN:Sun  SEL:Soil");
    printAt(1, 20, "START:Reset");
}

} // namespace PocketTerrarium

int main(void) {
    using namespace PocketTerrarium;

    consoleDemoInit();

    TerrariumState state;
    resetState(state);

    while (pmMainLoop()) {
        scanKeys();
        u32 down = keysDown();

        handleInput(state, down);
        stepSimulationTick(state);
        renderTerrariumScreen(state);

        swiWaitForVBlank();
    }

    return 0;
}
