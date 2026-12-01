#include<iostream>
#include <iostream>
#include <fstream>
#include <sstream>
#include <vector>
#include <queue>
#include <map>
#include <set>
#include <stack>
#include <algorithm>
#include <limits>
#include <stdexcept>
#include <cstring>
using namespace std;
template<class T>
void saveField(ofstream &out, const T &v){ out << v << '\n'; }
void saveField(ofstream &out, const string &v){ out << v << '\n'; }
template<class T>
bool readField(ifstream &in, T &v){ return static_cast<bool>(in >> v); }
bool readField(ifstream &in, string &v){ return static_cast<bool>(getline(in >> ws, v)); }
template<class T>
class Box 
{   T value;
public:
    Box(T v = T{}) : value(v) {}
    T get() const{ return value; }
};
template<>
class Box<string>
{ string value;
public:
    Box(string v = "") : value(std::move(v)) {}
    string get() const{ return value; }
};
template<class T>
T recursiveCount(const vector<T> &v, size_t i = 0)
{return i >= v.size() ? T{} : T{1} + recursiveCount(v, i + 1);
}
struct Camp
 { string venue, date, organizer;
    int capacity = 0;
    string services;
};
struct Participant
 {int id = 0;
    string name, contact;
    int age = 0;
    bool consent = false, attended = false;
};
struct Station { int id = 0;
    string service, staff;
    int capacity = 0, completed = 0;
    string slot;
};
struct Token 
{ int tokenNo = 0, participantId = 0, stationId = 0;
    string status = "Waiting", observation = "";
};
struct Referral 
{ int participantId = 0;
    string notes, destination, date, followup = "Pending";
};
class RecordBase {
public:
    virtual void display() const = 0;
    virtual ~RecordBase() = default;
};
class ParticipantRecord : public RecordBase {
    Participant p;
public:
    ParticipantRecord(Participant x) : p(std::move(x)) {}
    void display() const override
    {cout << "ID: " << p.id << " | " << p.name
             << " | Age: " << p.age
             << " | Contact: " << p.contact
             << " | Consent: " << (p.consent ? "Yes" : "No")
             << " | Attendance: " << (p.attended ? "Yes" : "No") << '\n';
    }
};
class CampSystem {
    Camp camp;
    vector<Participant> participants;
    vector<Station> stations;
    vector<Token> tokens;
    vector<Referral> referrals;
    queue<int> waitingByStation[20]; 
    int nextToken = 1;
    static int instances;
public:
    CampSystem() { ++instances; }
    ~CampSystem() { --instances; }
    CampSystem(const CampSystem &other)
        : camp(other.camp), participants(other.participants), stations(other.stations),
          tokens(other.tokens), referrals(other.referrals), nextToken(other.nextToken)
    {  ++instances;
        rebuildQueues();
    }
    CampSystem& operator=(const CampSystem &other)
    { if (this != &other) {
            camp = other.camp;
            participants = other.participants;
            stations = other.stations;
            tokens = other.tokens;
            referrals = other.referrals;
            nextToken = other.nextToken;
            rebuildQueues();
        }
        return *this;
    }
    static int countInstances() { return instances; }
    friend ostream& operator<<(ostream &os, const CampSystem &s)
    {  os << "Camp at " << s.camp.venue << " on " << s.camp.date
           << " | Capacity: " << s.camp.capacity;
        return os;
    }
    void rebuildQueues()
    {  for (auto &q : waitingByStation)
            q = queue<int>();
        for (const auto &t : tokens)
            if (t.status == "Waiting" && t.stationId >= 0 && t.stationId < (int)stations.size())
                waitingByStation[t.stationId].push(t.tokenNo);
    }
    void setupCamp()
    {  cout << "Venue: ";
        getline(cin, camp.venue);
        if (camp.venue.empty())
            throw runtime_error("Venue is mandatory.");
        cout << "Date (DD-MM-YYYY): ";
        getline(cin, camp.date);
        cout << "Organizer: ";
        getline(cin, camp.organizer);
        cout << "Camp capacity: ";
        camp.capacity = readInt(1, 100000);
        cout << "Available services: ";
        getline(cin, camp.services);
        cout << "Camp details saved.\n";
    }
    int readInt(int lo, int hi)
    { int x;
        while (!(cin >> x) || x < lo || x > hi) {
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            cout << "Enter a value from " << lo << " to " << hi << ": ";
        }
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        return x;
    }
    Participant* findParticipant(int id)
    { for (auto &p : participants)
            if (p.id == id)
                return &p;
        return nullptr;
    }
    Station* findStation(int id)
    { if (id >= 0 && id < (int)stations.size())
            return &stations[id];
        return nullptr;
    }
    void addParticipant()
    { Participant p;
        cout << "Participant ID: ";
        p.id = readInt(1, 999999);
        if (findParticipant(p.id))
            throw runtime_error("Duplicate participant ID.");
        cout << "Name: ";
        getline(cin, p.name);
        if (p.name.empty())
            throw runtime_error("Name is mandatory.");
        cout << "Age: ";
        p.age = readInt(0, 120);
        cout << "Contact: ";
        getline(cin, p.contact);
        if (p.contact.empty())
            throw runtime_error("Contact is mandatory.");
        cout << "Consent to participate? (1=yes, 0=no): ";
        p.consent = readInt(0, 1) == 1;
        participants.push_back(p);
        cout << "Participant registered.\n";
    }