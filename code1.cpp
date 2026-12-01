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