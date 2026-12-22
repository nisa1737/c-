#include <iostream>
#include <string>
using namespace std;

class BowlerProfile {
    string playerName;
    int divisionTier;

public:
    BowlerProfile(const string &name, int tier) : playerName(name), divisionTier(tier) { }

    string getPlayerName() const { return playerName; }
    int getDivisionTier() const { return divisionTier; }
};

class BowlerScorecard {
    BowlerProfile profile;              // HAS-A: icinde bir BowlerProfile nesnesi var
    int *framePins;
    int totalFrames;
    static int activeScorecardCount;    // butun nesneler icin TEK sayac

public:
    // Parametreli constructor
    BowlerScorecard(const string &name, int tier, int frames)
        : profile(name, tier), totalFrames(frames) {
        framePins = new int[totalFrames];
        for (int i = 0; i < totalFrames; i++)
            framePins[i] = 0;
        activeScorecardCount++;
    }

    // Copy constructor (deep copy): yeni yer ayirir, degerleri kopyalar
    BowlerScorecard(const BowlerScorecard &other)
        : profile(other.profile), totalFrames(other.totalFrames) {
        framePins = new int[totalFrames];
        for (int i = 0; i < totalFrames; i++)
            framePins[i] = other.framePins[i];
        activeScorecardCount++;
    }

    // Destructor
    ~BowlerScorecard() {
        delete[] framePins;
        activeScorecardCount--;
    }

    // Skorlari kaydeder, 0-10 disindaki degerleri duzeltir
    void recordFrameScores(const int *pins, int count) {
        for (int i = 0; i < count && i < totalFrames; i++) {
            if (pins[i] < 0)
                framePins[i] = 0;
            else if (pins[i] > 10)
                framePins[i] = 10;
            else
                framePins[i] = pins[i];
        }
    }

    // Her atisa lige gore puan ekler, 10'u gecemez
    void applyDivisionHandicap(int points) {
        int tierMultiplier = profile.getDivisionTier() - 1;
        int adjustment = points * tierMultiplier;
        for (int i = 0; i < totalFrames; i++) {
            framePins[i] += adjustment;
            if (framePins[i] > 10)
                framePins[i] = 10;
        }
    }

    // Toplam skor: son frame disindaki her strike icin +10
    int calculateTournamentScore() const {
        int total = 0;
        for (int i = 0; i < totalFrames; i++) {
            total += framePins[i];
            if (framePins[i] == 10 && i != totalFrames - 1)
                total += 10;
        }
        return total;
    }

    static int getActiveScorecardCount() { return activeScorecardCount; }
};

// static degisken sinifin disinda bir kez tanimlanir
int BowlerScorecard::activeScorecardCount = 0;

int main() {
    string name;
    int tier, frames;

    cout << "Enter Bowler Name: ";
    getline(cin, name);
    cout << "Enter Division Tier (1 = Pro, 2 = Semi-Pro, 3 = Amateur): ";
    cin >> tier;
    cout << "Enter Number of Frames Bowled: ";
    cin >> frames;

    int *pins = new int[frames];
    cout << "Enter pins knocked down for each of the " << frames << " frames (0-10):" << endl;
    for (int i = 0; i < frames; i++) {
        cout << "Frame " << i + 1 << ": ";
        cin >> pins[i];
    }

    BowlerScorecard original(name, tier, frames);
    original.recordFrameScores(pins, frames);
    delete[] pins;

    cout << endl << "--- Official Tournament Results ---" << endl;
    cout << "Active Scorecards Registered: " << BowlerScorecard::getActiveScorecardCount() << endl;
    cout << "Raw Tournament Score: " << original.calculateTournamentScore() << endl;

    BowlerScorecard simulation(original);    // copy constructor
    simulation.applyDivisionHandicap(2);

    cout << endl << "--- Handicap Simulation ---" << endl;
    cout << "Active Scorecards During Simulation: " << BowlerScorecard::getActiveScorecardCount() << endl;
    cout << "Simulated Handicap Score: " << simulation.calculateTournamentScore() << endl;
    cout << "Original Unmodified Score: " << original.calculateTournamentScore() << endl;

    return 0;
}
