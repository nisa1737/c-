#include <iostream>
#include <string>
using namespace std;

class Duration {
    int hours;
    int minutes;

    // Dakikayi 0-59 arasina getirir, fazlasini saate ekler
    void normalize() {
        hours += minutes / 60;
        minutes = minutes % 60;
    }

public:
    Duration() : hours(0), minutes(0) { }

    Duration(int h, int m) : hours(h), minutes(m) {
        normalize();
    }

    // d1 + d2: yeni bir Duration dondurur
    Duration operator+(const Duration &other) const {
        return Duration(hours + other.hours, minutes + other.minutes);
    }

    // d1 > d2: ilki daha uzunsa true
    bool operator>(const Duration &other) const {
        if (hours != other.hours)
            return hours > other.hours;
        return minutes > other.minutes;
    }

    // ++d1: bir dakika arttirir
    Duration& operator++() {
        minutes++;
        normalize();
        return *this;
    }

    // d1 == d2
    bool operator==(const Duration &other) const {
        return hours == other.hours && minutes == other.minutes;
    }

    friend ostream& operator<<(ostream &out, const Duration &d);
};

// cout << d1
ostream& operator<<(ostream &out, const Duration &d) {
    out << d.hours << " hours " << d.minutes << " minutes";
    return out;
}

class StudyPlan {
    string subject;
    Duration totalDuration;     // HAS-A: baslangicta 0 saat 0 dakika

public:
    StudyPlan(string s) : subject(s), totalDuration() { }

    // plan += d1: sureyi toplama ekler
    StudyPlan& operator+=(const Duration &d) {
        totalDuration = totalDuration + d;
        return *this;
    }

    friend ostream& operator<<(ostream &out, const StudyPlan &plan);
};

// cout << plan
ostream& operator<<(ostream &out, const StudyPlan &plan) {
    out << plan.subject << ": " << plan.totalDuration;
    return out;
}

int main() {
    Duration d1(1, 45);
    Duration d2(2, 30);
    Duration d3 = d1 + d2;

    cout << "Duration 1: " << d1 << endl;
    cout << "Duration 2: " << d2 << endl;
    cout << "Combined: " << d3 << endl;

    if (d1 > d2)
        cout << "Duration 1 is longer." << endl;
    else if (d2 > d1)
        cout << "Duration 2 is longer." << endl;
    else
        cout << "Durations have the same length." << endl;

    ++d1;
    cout << "Updated Duration 1: " << d1 << endl;

    Duration d4(1, 46);
    if (d1 == d4)
        cout << "Durations are equal." << endl;

    StudyPlan plan("Object Oriented Programming");
    plan += d1;
    plan += d2;
    cout << plan << endl;

    return 0;
}
