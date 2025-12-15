#include <iostream>
#include <iomanip>
#include <string>
#include <memory>
#include <vector>
#include <limits>

using namespace std;

// ---------------- Employee ----------------
class Employee {
protected:
    string name;
    int employeeNumber{};
    string hireDate;

public:
    class InvalidEmployeeNumber : public std::exception {
        const char* what() const noexcept override {
            return "Employee number must be between 0 and 9999.";
        }
    };

    Employee() = default;
    Employee(string n, int num, string date) { 
        setName(n);
        setEmployeeNumber(num);
        setHireDate(date);
    }

    virtual ~Employee() = default;

    void setName(const string& n) { name = n; }

    void setEmployeeNumber(int num) {
        if (num < 0 || num > 9999) throw InvalidEmployeeNumber();
        employeeNumber = num;
    }

    void setHireDate(const string& date) { hireDate = date; }

    string getName() const { return name; }
    int getEmployeeNumber() const { return employeeNumber; }
    string getHireDate() const { return hireDate; }

    virtual void print(ostream& os) const {
        os << "Name: " << name << "\n"
           << "Employee #: " << employeeNumber << "\n"
           << "Hire Date: " << hireDate << "\n";
    }

    friend ostream& operator<<(ostream& os, const Employee& e) {
        e.print(os);
        return os;
    }
};

// ---------------- ProductionWorker ----------------
class ProductionWorker : public Employee {
protected:
    int shift{};          // commonly 1=day, 2=night
    double hourlyPayRate{};

public:
    class InvalidShift : public std::exception {
        const char* what() const noexcept override {
            return "Shift must be 1 (Day) or 2 (Night).";
        }
    };

    class InvalidPayRate : public std::exception {
        const char* what() const noexcept override {
            return "Hourly pay rate cannot be negative.";
        }
    };

    ProductionWorker() = default;

    ProductionWorker(string n, int num, string date, int s, double rate)
        : Employee(n, num, date) {
        setShift(s);
        setHourlyPayRate(rate);
    }

    void setShift(int s) {
        if (s != 1 && s != 2) throw InvalidShift();
        shift = s;
    }

    void setHourlyPayRate(double rate) {
        if (rate < 0) throw InvalidPayRate();
        hourlyPayRate = rate;
    }

    int getShift() const { return shift; }
    double getHourlyPayRate() const { return hourlyPayRate; }

    void print(ostream& os) const override {
        Employee::print(os);
        os << "Class: ProductionWorker\n"
           << "Shift: " << (shift == 1 ? "Day (1)" : "Night (2)") << "\n"
           << "Hourly Pay Rate: $" << fixed << setprecision(2) << hourlyPayRate << "\n";
    }
};

// ---------------- ShiftSupervisor (derived) ----------------
class ShiftSupervisor : public Employee {
private:
    double annualSalary{};
    double annualBonus{};

public:
    ShiftSupervisor() = default;

    ShiftSupervisor(string n, int num, string date, double salary, double bonus)
        : Employee(n, num, date), annualSalary(salary), annualBonus(bonus) {}

    void setAnnualSalary(double s) { annualSalary = s; }
    void setAnnualBonus(double b) { annualBonus = b; }

    void print(ostream& os) const override {
        Employee::print(os);
        os << "Class: ShiftSupervisor\n"
           << "Annual Salary: $" << fixed << setprecision(2) << annualSalary << "\n"
           << "Annual Bonus:  $" << fixed << setprecision(2) << annualBonus << "\n";
    }
};

// ---------------- TeamLeader (derived from ProductionWorker) ----------------
class TeamLeader : public ProductionWorker {
private:
    double monthlyBonus{};
    int requiredTrainingHours{};
    int attendedTrainingHours{};

public:
    TeamLeader() = default;

    TeamLeader(string n, int num, string date, int s, double rate,
               double mBonus, int reqHrs, int attHrs)
        : ProductionWorker(n, num, date, s, rate),
          monthlyBonus(mBonus),
          requiredTrainingHours(reqHrs),
          attendedTrainingHours(attHrs) {}

    void print(ostream& os) const override {
        Employee::print(os);
        os << "Class: TeamLeader\n"
           << "Shift: " << (shift == 1 ? "Day (1)" : "Night (2)") << "\n"
           << "Hourly Pay Rate: $" << fixed << setprecision(2) << hourlyPayRate << "\n"
           << "Monthly Bonus: $" << fixed << setprecision(2) << monthlyBonus << "\n"
           << "Required Training Hours: " << requiredTrainingHours << "\n"
           << "Attended Training Hours: " << attendedTrainingHours << "\n";
    }
};

// ---------------- Safe input helpers ----------------
static void clearBadInput() {
    cin.clear();
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
}

static int readInt(const string& prompt) {
    int x;
    while (true) {
        cout << prompt;
        if (cin >> x) { clearBadInput(); return x; }
        cout << "Invalid input. Enter an integer.\n";
        clearBadInput();
    }
}

static double readDouble(const string& prompt) {
    double x;
    while (true) {
        cout << prompt;
        if (cin >> x) { clearBadInput(); return x; }
        cout << "Invalid input. Enter a number.\n";
        clearBadInput();
    }
}

static string readLine(const string& prompt) {
    cout << prompt;
    string s;
    getline(cin, s);
    return s;
}

// ---------------- Menu-driven client ----------------
int main() {
    vector<unique_ptr<Employee>> records;

    while (true) {
        cout << "\n=== Employee Menu ===\n"
             << "1) Enter ProductionWorker\n"
             << "2) Enter ShiftSupervisor\n"
             << "3) Enter TeamLeader\n"
             << "4) Quit\n";

        int choice = readInt("Choice: ");
        if (choice == 4) break;

        string name = readLine("Name: ");
        string hireDate = readLine("Hire date: ");

        // employee number validated via exception
        int empNum;
        while (true) {
            try {
                empNum = readInt("Employee number (0-9999): ");
                // validate using Employee's rule
                Employee temp;
                temp.setEmployeeNumber(empNum);
                break;
            } catch (const Employee::InvalidEmployeeNumber& e) {
                cout << e.what() << " Try again.\n";
            }
        }

        if (choice == 1) {
            auto pw = make_unique<ProductionWorker>();
            pw->setName(name);
            pw->setHireDate(hireDate);
            pw->setEmployeeNumber(empNum);

            while (true) {
                try {
                    int s = readInt("Shift (1=Day, 2=Night): ");
                    pw->setShift(s);
                    break;
                } catch (const ProductionWorker::InvalidShift& e) {
                    cout << e.what() << " Try again.\n";
                }
            }

            while (true) {
                try {
                    double rate = readDouble("Hourly pay rate: ");
                    pw->setHourlyPayRate(rate);
                    break;
                } catch (const ProductionWorker::InvalidPayRate& e) {
                    cout << e.what() << " Try again.\n";
                }
            }

            cout << "\n--- Validated Record ---\n" << *pw;
            records.push_back(std::move(pw));
        }
        else if (choice == 2) {
            double salary = readDouble("Annual salary: ");
            double bonus  = readDouble("Annual bonus: ");

            auto ss = make_unique<ShiftSupervisor>(name, empNum, hireDate, salary, bonus);
            cout << "\n--- Validated Record ---\n" << *ss;
            records.push_back(std::move(ss));
        }
        else if (choice == 3) {
            auto tl = make_unique<TeamLeader>();
            tl->setName(name);
            tl->setHireDate(hireDate);
            tl->setEmployeeNumber(empNum);

            while (true) {
                try {
                    int s = readInt("Shift (1=Day, 2=Night): ");
                    tl->setShift(s);
                    break;
                } catch (const ProductionWorker::InvalidShift& e) {
                    cout << e.what() << " Try again.\n";
                }
            }

            while (true) {
                try {
                    double rate = readDouble("Hourly pay rate: ");
                    tl->setHourlyPayRate(rate);
                    break;
                } catch (const ProductionWorker::InvalidPayRate& e) {
                    cout << e.what() << " Try again.\n";
                }
            }

            double monthlyBonus = readDouble("Monthly bonus: ");
            int reqHours = readInt("Required training hours: ");
            int attHours = readInt("Attended training hours: ");

            // simple setters (no extra exceptions required by your instructions)
            // (You can add more validation if your earlier project requires it.)
            // We'll just store them by reconstructing or adding setters if you prefer:
            *tl = TeamLeader(name, empNum, hireDate, tl->getShift(), tl->getHourlyPayRate(),
                            monthlyBonus, reqHours, attHours);

            cout << "\n--- Validated Record ---\n" << *tl;
            records.push_back(std::move(tl));
        }
        else {
            cout << "Invalid menu option.\n";
        }
    }

    cout << "\nGoodbye!\n";
    return 0;
}
