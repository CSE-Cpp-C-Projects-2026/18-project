 template <typename T>
    static bool readBinaryValue(ifstream &in, T &value) {
        in.read(reinterpret_cast<char *>(&value), sizeof(T));
        return static_cast<bool>(in);
    }
    static bool readBinaryString(ifstream &in, string &s) {
        size_t length = 0;
        if (!readBinaryValue(in, length)) return false;
        if (length > 1000000) throw runtime_error("Invalid binary string length.");
        s.assign(length, '\0');
        in.read(&s[0], static_cast<streamsize>(length));
        return static_cast<bool>(in);
    }
    void rebuildIndexes() {
        participantIds.clear();
        for (const auto &p : participants) participantIds.insert(p.id);
        stationWorkload.clear();
        stationQueues.clear();
        for (const auto &s : stations) stationQueues[s.id] = queue<int>();
        for (const auto &s : stations) stationWorkload[s.id] = s.served;
        while (!waitingQueue.empty()) waitingQueue.pop();
        for (const auto &t : tokens)
            if (t.status == "Waiting") { waitingQueue.push(t.number); stationQueues[t.stationId].push(t.number); }
        nextToken = 1;
        for (const auto &t : tokens) nextToken = max(nextToken, t.number + 1);
    }
public:
    CampSystem() { ++totalSystems; }
    CampSystem(const CampSystem &other)
        : camp(other.camp), campCreated(other.campCreated), participants(other.participants),
          stations(other.stations), tokens(other.tokens), referrals(other.referrals),
          activityLog(other.activityLog), participantIds(other.participantIds),
          stationWorkload(other.stationWorkload), waitingQueue(other.waitingQueue), stationQueues(other.stationQueues),
          recentActions(other.recentActions), nextToken(other.nextToken) { ++totalSystems; }
    ~CampSystem() { --totalSystems; }
    static int getTotalSystems() { return totalSystems; }

    void setupCamp() {
        Camp temp;
        temp.id = readLine("Camp ID: ");
        if (!validText(temp.id)) throw invalid_argument("Camp ID is required.");
        if (campCreated && temp.id != camp.id) throw logic_error("A camp is already created. Update its details instead.");
        temp.venue = readLine("Venue: ");
        temp.date = readLine("Date (DD-MM-YYYY): ");
        if (!validDate(temp.date)) throw invalid_argument("Enter a valid date in DD-MM-YYYY format.");
        temp.organizer = readLine("Organizer: ");
        if (!validText(temp.venue) || !validText(temp.date) || !validText(temp.organizer))
            throw invalid_argument("Venue, date and organizer are mandatory.");
        temp.capacity = readInt("Participant capacity: ", 1, 100000);
        camp = temp;
        campCreated = true;
        logAction("Camp created/updated: " + camp.id);
        cout << "Camp saved successfully.\n";
    }
    void addParticipant() {
        if (!campCreated) throw logic_error("Create the camp before registering participants.");
        Participant p;
        p.id = readLine("Participant ID: ");
        if (!validText(p.id) || p.id.find('|') != string::npos) throw invalid_argument("A valid participant ID is required.");
        if (participantIds.count(p.id)) throw logic_error("Duplicate participant ID. Registration rejected.");
        if (participants.size() >= static_cast<size_t>(camp.capacity)) throw runtime_error("Camp capacity is full.");
        p.name = readLine("Participant name: ");
        p.age = readInt("Age (1-120): ", 1, 120);
        p.contact = readLine("Contact number: ");
        if (!validText(p.name) || !validText(p.contact)) throw invalid_argument("Name and contact are mandatory.");
        int consent = readInt("Consent (1 = Yes, 0 = No): ", 0, 1);
        p.consent = consent == 1;
        if (!p.consent) throw logic_error("Registration requires participant consent.");
        p.attended = readInt("Attendance (1 = Present, 0 = Not present): ", 0, 1) == 1;
        participants.push_back(p);
        participantIds.insert(p.id);
        logAction("Participant registered: " + p.id);
        cout << "Participant registered successfully.\n";
    }
    void addStation() {
        Station s;
        s.id = readLine("Station ID: ");
        if (!validText(s.id)) throw invalid_argument("Station ID is required.");
        if (stationIndex(s.id) != -1) throw logic_error("Duplicate station ID.");
        s.name = readLine("Screening service name: ");
        s.staff = readLine("Assigned staff: ");
        s.slot = readLine("Operating slot: ");
        if (!validText(s.name) || !validText(s.staff) || !validText(s.slot))
            throw invalid_argument("Service, staff and operating slot are required.");
        s.capacity = readInt("Station capacity: ", 1, 100000);
        stations.push_back(s);
        stationWorkload[s.id] = 0;
        logAction("Station added: " + s.id);
        cout << "Screening station added.\n";
    }
    void registerToken() {
        string pid = readLine("Participant ID: ");
        int pi = participantIndex(pid);
        if (pi == -1) throw logic_error("Participant ID not found.");
        if (!participants[pi].attended) throw logic_error("Only attended participants can receive tokens.");
        string sid = readLine("Station ID: ");
        int si = stationIndex(sid);
        if (si == -1) throw logic_error("Station ID not found.");
        for (const auto &t : tokens)
            if (t.participantId == pid && t.stationId == sid && t.status != "Cancelled")
                throw logic_error("Duplicate transaction: this participant already has a token for this station.");
        int allocated = stations[si].served;
        for (const auto &oldToken : tokens)
            if (oldToken.stationId == sid && (oldToken.status == "Waiting" || oldToken.status == "In Progress")) ++allocated;
        if (allocated >= stations[si].capacity) throw runtime_error("Station capacity has been reached.");
        Token t;
        t.number = nextToken++;
        t.participantId = pid;
        t.stationId = sid;
        t.status = "Waiting";
        tokens.push_back(t);
        waitingQueue.push(t.number);
        stationQueues[sid].push(t.number);
        logAction("Token generated: " + to_string(t.number));
        cout << "Token generated successfully. Token number: " << t.number << '\n';
    }
    void processQueue() {
        if (tokens.empty()) { cout << "No tokens are available.\n"; return; }
        cout << "Waiting tokens (oldest first):\n";
        bool found = false;
        for (const auto &t : tokens) if (t.status == "Waiting") {
            cout << "Token " << t.number << " | Participant " << t.participantId << " | Station " << t.stationId << '\n';
            found = true;
        }
        if (!found) { cout << "No waiting tokens.\n"; return; }
        int number = readInt("Enter token number to process: ", 1, 100000000);
        int ti = tokenIndex(number);
        if (ti == -1 || tokens[ti].status != "Waiting") throw logic_error("Token is not in Waiting status.");
        queue<int> &stationQueue = stationQueues[tokens[ti].stationId];
        while (!stationQueue.empty()) {
            int frontIndex = tokenIndex(stationQueue.front());
            if (frontIndex != -1 && tokens[frontIndex].status == "Waiting") break;
            stationQueue.pop();
        }
        if (stationQueue.empty() || stationQueue.front() != number)
            throw logic_error("Process tokens in FIFO order for their screening station.");
        int si = stationIndex(tokens[ti].stationId);
        if (si == -1) throw logic_error("Related station record is missing.");
        int action = readInt("1. Complete screening  2. Refer participant: ", 1, 2);
        if (action == 1) {
            string observation = readLine("Enter non-diagnostic observation: ");
            if (!validText(observation)) throw invalid_argument("Observation cannot be blank.");
            tokens[ti].status = "In Progress";
            tokens[ti].observation = observation;
            tokens[ti].status = "Completed";
            ++stations[si].served;
            stationWorkload[stations[si].id] = stations[si].served;
            cout << "Screening marked Completed.\n";
        } else {
            string observation = readLine("Enter brief screening observation: ");
            if (!validText(observation)) throw invalid_argument("Observation cannot be blank.");
            // Create and validate the referral before changing the token status.
            createReferralFor(tokens[ti].participantId);
            tokens[ti].status = "Referred";
            tokens[ti].observation = observation;
            ++stations[si].served;
            stationWorkload[stations[si].id] = stations[si].served;
        }
        if (!stationQueue.empty()) stationQueue.pop();
        logAction("Token processed: " + to_string(number));
    }
    void cancelWaitingToken() {
        int number = readInt("Token number to cancel: ", 1, 100000000);
        int ti = tokenIndex(number);
        if (ti == -1) throw logic_error("Token not found.");
        if (tokens[ti].status != "Waiting")
            throw logic_error("Only a Waiting token can be cancelled.");
        tokens[ti].status = "Cancelled";
        // Stale cancelled entries are skipped when the station queue is next processed.
        logAction("Token cancelled: " + to_string(number));
        cout << "Waiting token cancelled successfully.\n";
    }
    void createReferralFor(const string &pid) {
        Referral r;
        r.id = readLine("Referral ID: ");
        if (!validText(r.id) || referralIndex(r.id) != -1) throw logic_error("Referral ID is blank or already exists.");
        r.participantId = pid;
        r.note = readLine("Referral note (staff-entered): ");
        r.destination = readLine("Destination type: ");
        r.date = readLine("Referral date (DD-MM-YYYY): ");
        if (!validDate(r.date)) throw invalid_argument("Enter a valid referral date in DD-MM-YYYY format.");
        if (!validText(r.note) || !validText(r.destination) || !validText(r.date))
            throw invalid_argument("Referral note, destination and date are required.");
        r.followupStatus = "Pending";
        referrals.push_back(r);
        logAction("Referral created: " + r.id);
        cout << "Referral recorded. No diagnosis or treatment advice is generated.\n";
    }
    void createReferral() {
        string pid = readLine("Participant ID: ");
        if (participantIndex(pid) == -1) throw logic_error("Participant ID not found.");
        createReferralFor(pid);
    }
    