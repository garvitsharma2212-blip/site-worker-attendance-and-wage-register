#include <iostream>
#include <cstring>
using namespace std;

class Worker {
public:
    int id;
    char name[50];
    double dailyWage;
    char attendance[32];

    Worker() {
        id = 0;
        dailyWage = 0;

        strcpy(name, "");

        for (int i = 1; i <= 31; i++) {
            attendance[i] = '-';
        }
    }

    int totalPresentDays() {
        int count = 0;

        for (int i = 1; i <= 31; i++) {
            if (attendance[i] == 'P') {
                count++;
            }
        }

        return count;
    }

    double calculateWage() {
        return totalPresentDays() * dailyWage;
    }

    void display() {
        cout << "\nWorker ID: " << id;
        cout << "\nName: " << name;
        cout << "\nDaily Wage: Rs. " << dailyWage;
        cout << "\nPresent Days: " << totalPresentDays();
        cout << "\nTotal Wage: Rs. " << calculateWage();
        cout << "\n--------------------------\n";
    }
};

class WageRegister {
private:
    Worker *workers;
    int count;
    int capacity;

    void resize() {
        int newCapacity = capacity * 2;

        Worker *temp = new Worker[newCapacity];

        for (int i = 0; i < count; i++) {
            temp[i] = workers[i];
        }

        delete[] workers;
        workers = temp;
        capacity = newCapacity;

        cout << "\nWorker storage resized successfully!";
    }

public:
    WageRegister() {
        count = 0;
        capacity = 2;
        workers = new Worker[capacity];
    }

    ~WageRegister() {
        delete[] workers;
    }

    void addWorker() {
        if (count == capacity) {
            resize();
        }

        Worker w;

        cout << "\nEnter Worker ID: ";
        cin >> w.id;

        if (searchWorker(w.id) != -1) {
            cout << "\nWorker ID already exists!";
            return;
        }

        cin.ignore(1000, '\n');

        cout << "Enter Worker Name: ";
        cin.getline(w.name, 50);

        cout << "Enter Daily Wage: ";
        cin >> w.dailyWage;

        if (w.dailyWage < 0) {
            cout << "\nInvalid wage!";
            return;
        }

        workers[count] = w;
        count++;

        cout << "\nWorker Added Successfully!";
    }

    int searchWorker(int id) {
        for (int i = 0; i < count; i++) {
            if (workers[i].id == id) {
                return i;
            }
        }

        return -1;
    }

    void markAttendance() {
        int id, day;
        char status;

        cout << "\nEnter Worker ID: ";
        cin >> id;

        int index = searchWorker(id);

        if (index == -1) {
            cout << "\nWorker Not Found!";
            return;
        }

        cout << "Enter Day (1-31): ";
        cin >> day;

        if (day < 1 || day > 31) {
            cout << "\nInvalid Day!";
            return;
        }

        cout << "Enter P for Present or A for Absent: ";
        cin >> status;

        if (status == 'P' || status == 'p') {
            workers[index].attendance[day] = 'P';
        }
        else if (status == 'A' || status == 'a') {
            workers[index].attendance[day] = 'A';
        }
        else {
            cout << "\nInvalid Attendance Status!";
            return;
        }

        cout << "\nAttendance Marked Successfully!";
    }

    void displayAll() {
        if (count == 0) {
            cout << "\nNo Workers Available!";
            return;
        }

        cout << "\n===== ALL WORKERS =====";

        for (int i = 0; i < count; i++) {
            workers[i].display();
        }
    }

    void searchAndDisplay() {
        int id;

        cout << "\nEnter Worker ID: ";
        cin >> id;

        int index = searchWorker(id);

        if (index == -1) {
            cout << "\nWorker Not Found!";
        }
        else {
            workers[index].display();
        }
    }

    void wageReport() {
        double total = 0;

        cout << "\n===== WAGE REPORT =====";

        for (int i = 0; i < count; i++) {
            workers[i].display();
            total += workers[i].calculateWage();
        }

        cout << "\nTotal Site Wage: Rs. " << total;
    }

    void filterByDay() {
        int day;

        cout << "\nEnter Day (1-31): ";
        cin >> day;

        if (day < 1 || day > 31) {
            cout << "\nInvalid Day!";
            return;
        }

        cout << "\n===== PRESENT WORKERS =====";

        for (int i = 0; i < count; i++) {
            if (workers[i].attendance[day] == 'P') {
                workers[i].display();
            }
        }
    }

    void sortWorkers() {
        for (int i = 0; i < count - 1; i++) {
            for (int j = 0; j < count - i - 1; j++) {
                if (workers[j].id > workers[j + 1].id) {
                    Worker temp = workers[j];
                    workers[j] = workers[j + 1];
                    workers[j + 1] = temp;
                }
            }
        }

        cout << "\nWorkers Sorted By ID!";
        displayAll();
    }
};

int main() {
    WageRegister register1;
    int choice;

    do {
        cout << "\n\n================================";
        cout << "\n SITE WORKER ATTENDANCE SYSTEM";
        cout << "\n================================";
        cout << "\n1. Add Worker";
        cout << "\n2. Mark Attendance";
        cout << "\n3. Display All Workers";
        cout << "\n4. Search Worker";
        cout << "\n5. Calculate Wage Report";
        cout << "\n6. Filter Present Workers";
        cout << "\n7. Sort Workers By ID";
        cout << "\n8. Exit";

        cout << "\n\nEnter Your Choice: ";
        cin >> choice;

        switch (choice) {
            case 1:
                register1.addWorker();
                break;

            case 2:
                register1.markAttendance();
                break;

            case 3:
                register1.displayAll();
                break;

            case 4:
                register1.searchAndDisplay();
                break;

            case 5:
                register1.wageReport();
                break;

            case 6:
                register1.filterByDay();
                break;

            case 7:
                register1.sortWorkers();
                break;

            case 8:
                cout << "\nThank You!";
                break;

            default:
                cout << "\nInvalid Choice!";
        }

    } while (choice != 8);

    return 0;
}
