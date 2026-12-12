#include <cctype>
#include <iostream>
#include <stdexcept>
#include <string>

using namespace std;

class UserAccount {
private:
    string username;
    string password;

public:
    explicit UserAccount(string user) : username(std::move(user)) {}

    void setPassword(const string& pwd) {
        if (pwd.length() < 6) {
            throw invalid_argument("Password must be at least 6 characters long.");
        }

        bool hasUpper = false, hasLower = false, hasDigit = false, hasSpecial = false;

        for (unsigned char ch : pwd) {
            if (isupper(ch)) hasUpper = true;
            else if (islower(ch)) hasLower = true;
            else if (isdigit(ch)) hasDigit = true;
            else if (ispunct(ch)) hasSpecial = true;
        }

        if (!hasUpper) throw invalid_argument("Password must contain at least one uppercase letter.");
        if (!hasLower) throw invalid_argument("Password must contain at least one lowercase letter.");
        if (!hasDigit) throw invalid_argument("Password must contain at least one digit.");
        if (!hasSpecial) throw invalid_argument("Password must contain at least one special character.");

        password = pwd;
        cout << "Password set successfully for user: " << username << "\n";
    }
};

int main() {
    UserAccount acc("rafi_dev");

    string testPasswords[] = {"abc", "abcdef", "Abcdef", "Abcde1", "Abcde1@"};

    for (const string& pwd : testPasswords) {
        try {
            cout << "Testing \"" << pwd << "\": ";
            acc.setPassword(pwd);
        } catch (const invalid_argument& e) {
            cout << "Validation Error - " << e.what() << "\n";
        }
    }

    return 0;
}