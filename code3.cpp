 void updateFollowup()
    {
        if (referrals.empty()) {
            cout << "No referrals.\n";
            return;
        }
        for (size_t i = 0; i < referrals.size(); i++)
            cout << i << " | Participant " << referrals[i].participantId
                 << " | " << referrals[i].destination
                 << " | " << referrals[i].followup << '\n';
        cout << "Referral index: ";
        int i = readInt(0, (int)referrals.size() - 1);
        cout << "Status: 1 Pending, 2 Contacted, 3 Completed, 4 Unable to Reach: ";
        int x = readInt(1, 4);
        const char *states[] = {"Pending", "Contacted", "Completed", "Unable to Reach"};
        referrals[i].followup = states[x - 1];
        cout << "Updated.\n";
    }
    void searchParticipant()
    {
        cout << "Participant ID: ";
        int id = readInt(1, 999999);
        Participant *p = findParticipant(id);
        if (!p) {
            cout << "Participant not found.\n";
            return;
        }
        ParticipantRecord pr(*p);
        RecordBase *bp = &pr;
        bp->display();
    }
    void modifyParticipant()
    {
        cout << "Participant ID: ";
        int id = readInt(1, 999999);
        Participant *p = findParticipant(id);
        if (!p)
            throw runtime_error("Participant not found.");
        cout << "New name (blank keeps current): ";
        string s;
        getline(cin, s);
        if (!s.empty())
            p->name = s;
        cout << "New contact (blank keeps current): ";
        getline(cin, s);
        if (!s.empty())
            p->contact = s;
        cout << "Participant updated.\n";
    }
    static bool byName(const Participant &a, const Participant &b) { return a.name < b.name; }
    void reports()
    {
        cout << "\n\n====================== CAMP REPORT ======================\nRegistrations: " << participants.size() << "\nAttendance: ";
        int attend = count_if(participants.begin(), participants.end(),
                              [](auto &p) { return p.attended; });
        cout << attend << "\nCompleted screenings: ";
        int completed = count_if(tokens.begin(), tokens.end(),
                                 [](auto &t) { return t.status == "Completed"; });
        cout << completed << "\nReferrals: " << referrals.size()
             << "\nPending follow-ups: "
             << count_if(referrals.begin(), referrals.end(),
                         [](auto &r) { return r.followup == "Pending"; })
             << "\n";
        for (auto &s : stations)
            cout << s.service << ": tokens="
                 << count_if(tokens.begin(), tokens.end(),
                             [&](auto &t) { return t.stationId == s.id; })
                 << ", completed=" << s.completed << '\n';
        if (participants.empty())
            cout << "No participant records yet.\n";
        if (referrals.empty())
            cout << "No referral records yet.\n";
    }
     void sortParticipants()
    {
        sort(participants.begin(), participants.end(), byName);
        cout << "Participants sorted by name:\n";
        for (auto &p : participants)
            cout << p.id << " | " << p.name << '\n';
    }
    void saveText()
    {
        ofstream out("camp_data.txt");
        if (!out)
            throw runtime_error("Cannot open text data file for writing.");
        out << camp.venue << '\n' << camp.date << '\n' << camp.organizer << '\n'
            << camp.capacity << '\n' << camp.services << '\n';
        out << participants.size() << '\n';
        for (auto &p : participants)
            out << p.id << '\n' << p.name << '\n' << p.age << '\n' << p.contact << '\n'
                << p.consent << '\n' << p.attended << '\n';
        out << stations.size() << '\n';
        for (auto &s : stations)
            out << s.id << '\n' << s.service << '\n' << s.staff << '\n'
                << s.capacity << '\n' << s.completed << '\n' << s.slot << '\n';
        out << tokens.size() << '\n';
        for (auto &t : tokens)
            out << t.tokenNo << '\n' << t.participantId << '\n' << t.stationId << '\n'
                << t.status << '\n' << t.observation << '\n';
        out << referrals.size() << '\n';
        for (auto &r : referrals)
            out << r.participantId << '\n' << r.notes << '\n' << r.destination << '\n'
                << r.date << '\n' << r.followup << '\n';
        if (!out)
            throw runtime_error("Text file write failed.");
        cout << "\n [OK] Data saved successfully to camp_data.txt\n";
    }