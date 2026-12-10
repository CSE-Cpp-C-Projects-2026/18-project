 void updateFollowup() {
        string id = readLine("Referral ID: ");
        int index = referralIndex(id);
        if (index == -1) throw logic_error("Referral not found.");
        cout << "1. Pending  2. Contacted  3. Completed  4. Unable to Reach\n";
        int choice = readInt("New follow-up status: ", 1, 4);
        static const string statuses[] = {"Pending", "Contacted", "Completed", "Unable to Reach"};
        const string oldStatus = referrals[index].followupStatus;
        const string newStatus = statuses[choice - 1];
        bool allowed = false;
        if (oldStatus == "Pending")
            allowed = (newStatus == "Contacted" || newStatus == "Unable to Reach");
        else if (oldStatus == "Contacted")
            allowed = (newStatus == "Completed" || newStatus == "Unable to Reach");
        else if (oldStatus == "Unable to Reach")
            allowed = (newStatus == "Contacted");
        else if (oldStatus == "Completed")
            allowed = false;
        if (!allowed)
            throw logic_error("Invalid follow-up transition from " + oldStatus + " to " + newStatus + ".");

        referrals[index].followupStatus = newStatus;
        logAction("Follow-up updated: " + id + " (" + oldStatus + " -> " + newStatus + ")");
        cout << "Follow-up status updated.\n";
    }
    void searchParticipant() const {
        string id = readLine("Enter participant ID to search: ");
        int i = participantIndex(id);
        if (i == -1) { cout << "Participant not found.\n"; return; }
        const Participant &p = participants[i];
        cout << "\nParticipant details\nID: " << p.id << "\nName: " << p.name
             << "\nAge: " << p.age << "\nContact: " << p.contact
             << "\nConsent: " << (p.consent ? "Yes" : "No")
             << "\nAttendance: " << (p.attended ? "Present" : "Absent") << '\n';
    }
    void modifyParticipant() {
        string id = readLine("Participant ID to update: ");
        int i = participantIndex(id);
        if (i == -1) throw logic_error("Participant not found.");
        string name = readLine("New name (leave blank to keep current): ");
        string contact = readLine("New contact (leave blank to keep current): ");
        if (!name.empty()) participants[i].name = name;
        if (!contact.empty()) participants[i].contact = contact;
        int ageChoice = readInt("Change age? (1 = Yes, 0 = No): ", 0, 1);
        if (ageChoice) participants[i].age = readInt("New age (1-120): ", 1, 120);
        logAction("Participant modified: " + id);
        cout << "Participant details updated.\n";
    }
    void listParticipants() const {
        if (participants.empty()) { cout << "No participant records found.\n"; return; }
        printSection("Participant List");
        auto found = find_if(participants.begin(), participants.end(), [](const Participant &p) { return p.attended; });
        if (found != participants.end()) cout << "At least one participant is marked present.\n";
        for (const auto &p : participants)
            cout << p.id << " | " << p.name << " | Age " << p.age << " | "
                 << (p.attended ? "Present" : "Absent") << '\n';
    }
    void filterRecords() const {
        cout << "\nFilter options\n";
        cout << "1. Participants by attendance\n";
        cout << "2. Participants by age\n";
        cout << "3. Screening tokens by status\n";
        cout << "4. Screening tokens by station ID\n";
        cout << "5. Referrals by follow-up status\n";
        cout << "6. Referrals by exact date\n";
        int choice = readInt("Choose filter: ", 1, 6);
        bool found = false;
        if (choice == 1) {
            int present = readInt("1 = Present, 0 = Absent: ", 0, 1);
            for (const auto &p : participants) if (p.attended == (present == 1)) {
                cout << p.id << " | " << p.name << " | " << (p.attended ? "Present" : "Absent") << '\n';
                found = true;
            }
        } else if (choice == 2) {
            int age = readInt("Enter exact age: ", 1, 120);
            for (const auto &p : participants) if (p.age == age) {
                cout << p.id << " | " << p.name << " | Age " << p.age << '\n';
                found = true;
            }
        } else if (choice == 3) {
            cout << "Statuses: Waiting, In Progress, Completed, Referred, Cancelled\n";
            string status = readLine("Enter exact status: ");
            const set<string> allowed = {"Waiting", "In Progress", "Completed", "Referred", "Cancelled"};
            if (!allowed.count(status)) throw invalid_argument("Unknown token status.");
            for (const auto &t : tokens) if (t.status == status) {
                cout << "Token " << t.number << " | Participant " << t.participantId
                     << " | Station " << t.stationId << '\n';
                found = true;
            }
        } else if (choice == 4) {
            string stationId = readLine("Enter station ID: ");
            if (stationIndex(stationId) == -1) throw logic_error("Station ID not found.");
            for (const auto &t : tokens) if (t.stationId == stationId) {
                cout << "Token " << t.number << " | Participant " << t.participantId
                     << " | Status " << t.status << '\n';
                found = true;
            }
        } else if (choice == 5) {
            cout << "Statuses: Pending, Contacted, Completed, Unable to Reach\n";
            string status = readLine("Enter follow-up status: ");
            const set<string> allowed = {"Pending", "Contacted", "Completed", "Unable to Reach"};
            if (!allowed.count(status)) throw invalid_argument("Unknown follow-up status.");
            for (const auto &r : referrals) if (r.followupStatus == status) {
                cout << r.id << " | Participant " << r.participantId << " | " << r.date << '\n';
                found = true;
            }
        } else {
            string date = readLine("Enter referral date (DD-MM-YYYY): ");
            if (!validDate(date)) throw invalid_argument("Enter a valid date in DD-MM-YYYY format.");
            for (const auto &r : referrals) if (r.date == date) {
                cout << r.id << " | Participant " << r.participantId
                     << " | " << r.followupStatus << '\n';
                found = true;
            }
        }
        if (!found) cout << "No records match the selected filter.\n";
    }
    void sortParticipants() const {
        if (participants.empty()) { cout << "No records to sort.\n"; return; }
        cout << "Sort participants by: 1. Name  2. ID  3. Age\n";
        int choice = readInt("Choose sorting field: ", 1, 3);
        vector<Participant> sorted = participants;
        if (choice == 1) {
            sort(sorted.begin(), sorted.end(), [](const Participant &a, const Participant &b) {
                if (a.name != b.name) return a.name < b.name;
                return a.id < b.id;
            });
        } else if (choice == 2) {
            sort(sorted.begin(), sorted.end(), [](const Participant &a, const Participant &b) {
                return a.id < b.id;
            });
        } else {
            sort(sorted.begin(), sorted.end(), [](const Participant &a, const Participant &b) {
                if (a.age != b.age) return a.age < b.age;
                return a.name < b.name;
            });
        }
        cout << "Sorted participant records:\n";
        for (const auto &p : sorted) {
            ParticipantRecord record(p.id, p.name, p.age);
            record.display();
        }
        if (!sorted.empty()) {
            ParticipantRecord first(sorted.front().id, sorted.front().name, sorted.front().age);
            showPrivateId(first);
        }
    }
    