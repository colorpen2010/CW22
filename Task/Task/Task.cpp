#include <iostream>
#include <iomanip>
#include <windows.h>

class Time {
private:
    int hours;
    int minutes;
    int seconds;

    void normalize() {
        if (seconds >= 60) {
            minutes += seconds / 60;
            seconds %= 60;
        }
        if (minutes >= 60) {
            hours += minutes / 60;
            minutes %= 60;
        }
    }

    int toSeconds() const {
        return hours * 3600 + minutes * 60 + seconds;
    }

public:
    Time(int h = 0, int m = 0, int s = 0) : hours(h), minutes(m), seconds(s) {
        normalize();
    }

    Time operator+(const Time& other) const {
        return Time(hours + other.hours, minutes + other.minutes, seconds + other.seconds);
    }

    Time operator-(const Time& other) const {
        int difference = toSeconds() - other.toSeconds();
        if (difference < 0) {
            difference = 0;
        }
        return Time(difference / 3600, (difference % 3600) / 60, difference % 60);
    }

    friend std::ostream& operator<<(std::ostream& output, const Time& time) {
        output << std::setfill('0') << std::setw(2) << time.hours << ':'
               << std::setw(2) << time.minutes << ':'
               << std::setw(2) << time.seconds << std::setfill(' ');
        return output;
    }

    friend std::istream& operator>>(std::istream& input, Time& time) {
        int h, m, s;
        if (input >> h) {
            input >> std::ws;
            if (input.peek() == ':') input.get();
            if (!(input >> m)) return input;
            input >> std::ws;
            if (input.peek() == ':') input.get();
            if (!(input >> s)) return input;
            time = Time(h, m, s);
        }
        return input;
    }
};

int main() {
    SetConsoleCP(CP_UTF8);
    SetConsoleOutputCP(CP_UTF8);

    Time first;
    Time second;

    std::cout << "Введіть перший час (години хвилини секунди або HH:MM:SS): ";
    std::cin >> first;
    std::cout << "Введіть другий час (години хвилини секунди або HH:MM:SS): ";
    std::cin >> second;

    Time sum = first + second;
    Time difference = first - second;

    std::cout << "Перший час: " << first << '\n';
    std::cout << "Другий час: " << second << '\n';
    std::cout << "Сума: " << sum << '\n';
    std::cout << "Різниця: " << difference << '\n';

    return 0;
}
