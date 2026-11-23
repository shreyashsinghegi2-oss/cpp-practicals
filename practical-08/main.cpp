// Practical 08: Singleton design pattern (application settings).
#include <iostream>
#include <string>
using namespace std;

class AppSettings {
    string theme_ = "light";
    int fontSize_ = 12;
    AppSettings() { cout << "AppSettings created (only once)\n"; }   // private constructor
public:
    AppSettings(const AppSettings&) = delete;                        // no copies
    AppSettings& operator=(const AppSettings&) = delete;

    static AppSettings& instance() {
        static AppSettings s;                    // created on first use; thread-safe since C++11
        return s;
    }
    const string& theme() const { return theme_; }
    int fontSize() const { return fontSize_; }
    void setTheme(const string& t) { theme_ = t; }
    void setFontSize(int f) { if (f >= 8 && f <= 40) fontSize_ = f; }
};

void somewhereElseInTheProgram() {
    cout << "other function sees theme = " << AppSettings::instance().theme()
         << ", font = " << AppSettings::instance().fontSize() << '\n';
}

int main() {
    AppSettings& a = AppSettings::instance();
    AppSettings& b = AppSettings::instance();
    cout << "same object? " << (&a == &b ? "yes" : "no") << '\n';
    a.setTheme("dark");
    a.setFontSize(16);
    cout << "b sees theme = " << b.theme() << ", font = " << b.fontSize() << '\n';
    somewhereElseInTheProgram();
    // AppSettings c;                 // would NOT compile: constructor is private
    return 0;
}
