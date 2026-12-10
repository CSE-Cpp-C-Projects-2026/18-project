#include <iostream>
#include <iomanip>
#include <fstream>
#include <sstream>
#include <vector>
#include <list>
#include <set>
#include <map>
#include <queue>
#include <stack>
#include <algorithm>
#include <string>
#include <limits>
#include <stdexcept>
#include <ctime>
#include <cstdio>
#include <cctype>
using namespace std;
inline bool hasText(const string &value) {
    return !value.empty() && value.find_first_not_of(" \\t") != string::npos;
}
bool validDate(const string &date) {
    if (date.size() != 10 || date[2] != '-' || date[5] != '-') return false;
    for (size_t i = 0; i < date.size(); ++i)
        if (i != 2 && i != 5 && !isdigit(static_cast<unsigned char>(date[i]))) return false;
    int day = stoi(date.substr(0, 2));
    int month = stoi(date.substr(3, 2));
    int year = stoi(date.substr(6, 4));
    if (year < 1900 || month < 1 || month > 12) return false;
    const int daysInMonth[] = {31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31};
    int maxDay = daysInMonth[month - 1];
    bool leap = (year % 400 == 0) || (year % 4 == 0 && year % 100 != 0);
    if (month == 2 && leap) maxDay = 29;
    return day >= 1 && day <= maxDay;
}
int dateKey(const string &date) {
    if (!validDate(date)) return 0;
    return stoi(date.substr(6, 4)) * 10000
         + stoi(date.substr(3, 2)) * 100
         + stoi(date.substr(0, 2));
}
int todayKey() {
    time_t now = time(nullptr);
    tm *local = localtime(&now);
    if (!local) return 0;
    return (local->tm_year + 1900) * 10000
         + (local->tm_mon + 1) * 100
         + local->tm_mday;
}
void printSection() { cout << "\n-----------------------------------------------\n"; }
void printSection(const string &heading) { cout << "\n--- " << heading << " ---\n"; }
void showMessage(const string &message = "Operation completed.") { cout << message << '\n'; }
struct Camp {
    string id, venue, date, organizer;
    int capacity = 0;
};
struct Participant {
    string id, name, contact;
    int age = 0;
    bool consent = false;
    bool attended = false;
};
struct Station {
    string id, name, staff, slot;
    int capacity = 0;
    int served = 0;
};
struct Token {
    int number = 0;
    string participantId, stationId, status;
    string observation;
};
struct Referral {
    string id, participantId, note, destination, date, followupStatus;
};
template <typename T>
void showValue(const string &label, const T &value) {
    cout << label << value << '\n';
}
template <typename T>
class Box {
    T value;
public:
    Box(T v = T()) : value(v) {}
    T get() const { return value; }
};
template <>
class Box<string> {
    string value;
public:
    Box(string v = "") : value(v) {}
    string get() const { return "Record: " + value; }
};
class RecordBase {
protected:
    string recordId;
public:
    RecordBase() : recordId("") {}
    explicit RecordBase(const string &id) : recordId(id) {}
    RecordBase(const RecordBase &other) : recordId(other.recordId) {}
    RecordBase &operator=(const RecordBase &other) { recordId = other.recordId; return *this; }
    virtual void display() const = 0;
    virtual ~RecordBase() {}
};
class ParticipantRecord : public RecordBase {
    string participantName;
    int participantAge;
public:
    ParticipantRecord() : RecordBase(), participantName(""), participantAge(0) {}
    ParticipantRecord(const string &id, const string &name, int age)
        : RecordBase(id), participantName(name), participantAge(age) {}
    ParticipantRecord(const ParticipantRecord &p)
        : RecordBase(p), participantName(p.participantName), participantAge(p.participantAge) {}
    void display() const override {
        cout << "ID: " << recordId << " | Name: " << participantName
             << " | Age: " << participantAge << '\n';
    }
    bool operator<(const ParticipantRecord &other) const {
        return participantName < other.participantName;
    }
    friend void showPrivateId(const ParticipantRecord &p);
};
void showPrivateId(const ParticipantRecord &p) {
    cout << "Participant ID (friend function): " << p.recordId << '\n';
}
class CampSystem {
private:
    Camp camp;
    bool campCreated = false;
    vector<Participant> participants;
    vector<Station> stations;
    vector<Token> tokens;
    vector<Referral> referrals;
    list<string> activityLog;
    set<string> participantIds;
    map<string, int> stationWorkload;
    queue<int> waitingQueue; 
    map<string, queue<int>> stationQueues; 
    stack<string> recentActions;
    int nextToken = 1;
    static int totalSystems;
    static string readLine(const string &prompt) {
        cout << prompt;
        string value;
        getline(cin, value);
        return value;
    }
    static int readInt(const string &prompt, int minimum, int maximum) {
        while (true) {
            cout << prompt;
            string line;
            getline(cin, line);
            stringstream ss(line);
            int value;
            char extra;
            if ((ss >> value) && !(ss >> extra) && value >= minimum && value <= maximum)
                return value;
            cout << "Invalid number. Enter a value from " << minimum << " to " << maximum << ".\n";
        }
    }
    static bool validText(const string &s) { return hasText(s); }
    int participantIndex(const string &id) const {
        for (size_t i = 0; i < participants.size(); ++i)
            if (participants[i].id == id) return static_cast<int>(i);
        return -1;
    }
    int stationIndex(const string &id) const {
        for (size_t i = 0; i < stations.size(); ++i)
            if (stations[i].id == id) return static_cast<int>(i);
        return -1;
    }
    int tokenIndex(int number) const {
        for (size_t i = 0; i < tokens.size(); ++i)
            if (tokens[i].number == number) return static_cast<int>(i);
        return -1;
    }
    int referralIndex(const string &id) const {
        for (size_t i = 0; i < referrals.size(); ++i)
            if (referrals[i].id == id) return static_cast<int>(i);
        return -1;
    }
    static bool isActive(const string &status) {
        return status == "Waiting" || status == "In Progress";
    }
    void logAction(const string &message) {
        activityLog.push_back(message);
        recentActions.push(message);
        if (activityLog.size() > 100) activityLog.pop_front();
    }
    int countCompletedRecursive(size_t index) const {
        if (index >= tokens.size()) return 0;
        return (tokens[index].status == "Completed" ? 1 : 0) + countCompletedRecursive(index + 1);
    }
    static void writeString(ofstream &out, const string &s) { out << quoted(s) << '\n'; }
    static bool readString(ifstream &in, string &s) { return static_cast<bool>(in >> quoted(s)); }
    template <typename T>
    static void writeBinaryValue(ofstream &out, const T &value) {
        out.write(reinterpret_cast<const char *>(&value), sizeof(T));
        if (!out) throw runtime_error("Unable to write binary data.");
    }
    static void writeBinaryString(ofstream &out, const string &s) {
        size_t length = s.size();
        writeBinaryValue(out, length);
        out.write(s.data(), static_cast<streamsize>(length));
        if (!out) throw runtime_error("Unable to write binary text.");
    }  
    