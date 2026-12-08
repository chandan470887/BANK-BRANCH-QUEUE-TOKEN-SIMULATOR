#include <iostream>
#include <iomanip>
#include <stdexcept>
#include <cstring>
using namespace std;

// A token contains the customer's token number, service type and arrival time.
struct Token {
    int tokenNumber;
    char serviceType[20];
    int arrivalTime;

    Token() {
        tokenNumber = 0;
        strcpy(serviceType, "Unknown");
        arrivalTime = 0;
    }

    Token(int number, const char* service, int arrival) {
        tokenNumber = number;
        strncpy(serviceType, service, sizeof(serviceType) - 1);
        serviceType[sizeof(serviceType) - 1] = '\0';
        arrivalTime = arrival;
    }
};

// Allows Token objects to be printed by the generic queue.
ostream& operator<<(ostream& out, const Token& token) {
    out << "T" << setw(3) << setfill('0') << token.tokenNumber
        << setfill(' ') << "   "
        << left << setw(14) << token.serviceType
        << right << setw(8) << token.arrivalTime;
    return out;
}

// Generic queue implemented using a dynamically allocated circular array.
// No STL containers are used.
template <class T>
class TokenQueue {
private:
    T* items;
    int capacity;
    int frontIndex;
    int rearIndex;
    int count;

public:
    explicit TokenQueue(int size = 10) {
        if (size <= 0) {
            throw invalid_argument("Queue capacity must be greater than zero.");
        }

        capacity = size;
        items = new T[capacity];
        frontIndex = 0;
        rearIndex = -1;
        count = 0;

        cout << "[Constructor] Queue created with capacity " << capacity << ".\n";
    }

    // Copying is disabled to avoid accidental shallow copies of dynamic memory.
    TokenQueue(const TokenQueue&) = delete;
    TokenQueue& operator=(const TokenQueue&) = delete;

    ~TokenQueue() {
        delete[] items;
        cout << "\n[Destructor] Queue memory released successfully.\n";
    }

    bool isEmpty() const {
        return count == 0;
    }

    bool isFull() const {
        return count == capacity;
    }

    int getCount() const {
        return count;
    }

    int getCapacity() const {
        return capacity;
    }

    void enqueue(const T& value) {
        if (isFull()) {
            throw overflow_error("Queue is full. Please wait for a counter to call a token.");
        }

        rearIndex = (rearIndex + 1) % capacity;
        items[rearIndex] = value;
        count++;
    }

    T dequeue() {
        if (isEmpty()) {
            throw underflow_error("Queue is empty. No customer is waiting.");
        }

        T value = items[frontIndex];
        frontIndex = (frontIndex + 1) % capacity;
        count--;
        return value;
    }

    void display() const {
        if (isEmpty()) {
            cout << "\nNo customers are currently waiting.\n";
            return;
        }

        cout << "\n---------------- WAITING QUEUE ----------------\n";
        cout << left << setw(12) << "Token"
             << setw(16) << "Service"
             << right << setw(12) << "Arrival(min)\n";
        cout << "-----------------------------------------------\n";

        for (int i = 0; i < count; i++) {
            int index = (frontIndex + i) % capacity;
            cout << items[index] << '\n';
        }
        cout << "-----------------------------------------------\n";
        cout << "Customers waiting: " << count << "/" << capacity << '\n';
    }
};

class Counter {
private:
    TokenQueue<Token> queue;
    int nextTokenNumber;
    int currentTime;
    int totalServed;

    const char* getServiceName(int choice) const {
        switch (choice) {
            case 1: return "Deposit";
            case 2: return "Withdrawal";
            case 3: return "Enquiry";
            default: return "Unknown";
        }
    }

    int getServiceDuration(const char* service) const {
        if (strcmp(service, "Deposit") == 0) return 3;
        if (strcmp(service, "Withdrawal") == 0) return 4;
        return 2;
    }

public:
    Counter() : queue(10) {
        nextTokenNumber = 1;
        currentTime = 0;
        totalServed = 0;
    }

    void issueToken() {
        cout << "\nSelect banking service:\n";
        cout << "1. Deposit\n";
        cout << "2. Withdrawal\n";
        cout << "3. Enquiry\n";
        cout << "Enter choice: ";

        int choice;
        if (!(cin >> choice)) {
            cin.clear();
            cin.ignore(10000, '\n');
            throw invalid_argument("Invalid input. Please enter a number.");
        }

        if (choice < 1 || choice > 3) {
            throw invalid_argument("Invalid service choice. Select 1, 2 or 3.");
        }

        Token customer(nextTokenNumber, getServiceName(choice), currentTime);
        queue.enqueue(customer);

        cout << "\nToken issued successfully!\n";
        cout << "Token Number : T" << setw(3) << setfill('0')
             << nextTokenNumber << setfill(' ') << '\n';
        cout << "Service      : " << customer.serviceType << '\n';
        cout << "Arrival Time : " << currentTime << " minute(s)\n";

        nextTokenNumber++;
        currentTime++; // Each token-issuing event advances simulated time by one minute.
    }

    void callNextToken() {
        Token customer = queue.dequeue();

        int waitingTime = currentTime - customer.arrivalTime;
        int serviceDuration = getServiceDuration(customer.serviceType);

        cout << "\n============== COUNTER CALL ==============\n";
        cout << "Now serving   : T" << setw(3) << setfill('0')
             << customer.tokenNumber << setfill(' ') << '\n';
        cout << "Service       : " << customer.serviceType << '\n';
        cout << "Arrival time  : " << customer.arrivalTime << " minute(s)\n";
        cout << "Current time  : " << currentTime << " minute(s)\n";
        cout << "Waiting time  : " << waitingTime << " minute(s)\n";
        cout << "Service time  : " << serviceDuration << " minute(s)\n";
        cout << "==========================================\n";

        currentTime += serviceDuration;
        totalServed++;
    }

    void showStatus() const {
        cout << "\n=============== BANK STATUS ===============\n";
        cout << "Simulated time       : " << currentTime << " minute(s)\n";
        cout << "Next token number    : T" << setw(3) << setfill('0')
             << nextTokenNumber << setfill(' ') << '\n';
        cout << "Customers waiting    : " << queue.getCount() << '\n';
        cout << "Customers served     : " << totalServed << '\n';
        cout << "Queue capacity       : " << queue.getCapacity() << '\n';
        cout << "===========================================\n";
    }

    void showQueue() const {
        queue.display();
    }
};

int main() {
    Counter bank;
    int choice;

    cout << "====================================================\n";
    cout << "       BANK BRANCH QUEUE TOKEN SIMULATOR\n";
    cout << "                    PROJECT P210\n";
    cout << "====================================================\n";
    cout << "Simulation note: time is measured in simulated minutes.\n";

    do {
        cout << "\n---------------- MAIN MENU ----------------\n";
        cout << "1. Issue New Token\n";
        cout << "2. Call Next Token\n";
        cout << "3. Display Waiting Queue\n";
        cout << "4. Show Bank Status\n";
        cout << "5. Exit\n";
        cout << "Enter your choice: ";

        if (!(cin >> choice)) {
            cin.clear();
            cin.ignore(10000, '\n');
            cout << "\nError: Please enter a valid menu number.\n";
            continue;
        }

        try {
            switch (choice) {
                case 1:
                    bank.issueToken();
                    break;
                case 2:
                    bank.callNextToken();
                    break;
                case 3:
                    bank.showQueue();
                    break;
                case 4:
                    bank.showStatus();
                    break;
                case 5:
                    cout << "\nThank you for using Bank Branch Queue Token Simulator!\n";
                    break;
                default:
                    cout << "\nInvalid choice. Please select from 1 to 5.\n";
            }
        }
        catch (const exception& e) {
            cout << "\n[Exception] " << e.what() << '\n';
        }

    } while (choice != 5);

    return 0;
}
