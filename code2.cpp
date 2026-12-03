 void addStation()
    {   Station s;
        s.id = (int)stations.size();
        cout << "Service/station name: ";
        getline(cin, s.service);
        if (s.service.empty())
            throw runtime_error("Service name is mandatory.");
        cout << "Assigned staff: ";
        getline(cin, s.staff);
        if (s.staff.empty())
            throw runtime_error("Staff name is mandatory.");
        cout << "Station capacity: ";
        s.capacity = readInt(1, 100000);
        cout << "Operating slot: ";
        getline(cin, s.slot);
        stations.push_back(s);
        cout << "Station added. Station ID: " << s.id << '\n';
    }
    void registerToken()
    {   cout << "Participant ID: ";
        int pid = readInt(1, 999999);
        Participant *p = findParticipant(pid);
        if (!p)
            throw runtime_error("Participant not found.");
        if (!p->consent)
            throw runtime_error("Participant has not provided consent.");
        p->attended = true;
        if (stations.empty())
            throw runtime_error("No screening stations configured.");
        listStations();
        cout << "Station ID: ";
        int sid = readInt(0, (int)stations.size() - 1);
        Station &s = stations[sid];
        int active = 0;
        for (auto &t : tokens)
            if (t.stationId == sid && (t.status == "Waiting" || t.status == "In Progress"))
                active++;
        if (active >= s.capacity)
            throw runtime_error("Station capacity reached.");
        for (auto &t : tokens)
            if (t.participantId == pid && t.stationId == sid
                && (t.status == "Waiting" || t.status == "In Progress"))
                throw runtime_error("Duplicate active token prevented.");
        Token t;
        t.tokenNo = nextToken++;
        t.participantId = pid;
        t.stationId = sid;
        tokens.push_back(t);
        waitingByStation[sid].push(t.tokenNo);
        cout << "Token generated: " << t.tokenNo << " (Waiting)\n";
    }
    void listStations()
    {  for (auto &s : stations)
            cout << "ID " << s.id << " | " << s.service
                 << " | Staff: " << s.staff
                 << " | Capacity: " << s.capacity
                 << " | Slot: " << s.slot << '\n';
    }
    Token* findToken(int no)
    { for (auto &t : tokens)
            if (t.tokenNo == no)
                return &t;
        return nullptr;
    }
    void processQueue()
    { if (stations.empty())
            throw runtime_error("No stations available.");
        listStations();
        cout << "Station ID: ";
        int sid = readInt(0, (int)stations.size() - 1);
        auto &q = waitingByStation[sid];
        if (q.empty()) {
            cout << "No waiting tokens.\n";
            return;
        }
        cout << "Next waiting token: " << q.front() << "\n";
        cout << "Start this token? (1=yes): ";
        if (readInt(0, 1) == 0)
            return;
        int no = q.front();
        q.pop();
        Token *t = findToken(no);
        if (!t || t->status != "Waiting")
            throw runtime_error("Invalid queue state.");
        t->status = "In Progress";
        cout << "Enter observation (administrative, non-diagnostic): ";
        getline(cin, t->observation);
        cout << "Mark completed (1) or referred (2): ";
        int choice = readInt(1, 2);
        t->status = choice == 1 ? "Completed" : "Referred";
        if (choice == 1)
            stations[sid].completed++;
        else
            createReferral(t->participantId);
        cout << "Token status updated.\n";
    }
    void createReferral(int pid)
    {    Referral r;
        r.participantId = pid;
        cout << "Referral notes: ";
        getline(cin, r.notes);
        cout << "Destination type: ";
        getline(cin, r.destination);
        cout << "Referral date: ";
        getline(cin, r.date);
        referrals.push_back(r);
    }