// ============================================================
// PLAPS - Programming Learning Analytics & Personalisation System
// Main Program - Connects all 4 Tasks
//
// Task 1: Learner Registration & Session Management
//         -> Data Structure: Queue (Linked List + Circular Array)
//
// Task 2: Activity Navigation & Session Flow
//         -> Data Structure: Stack (Linked List)
//
// Task 3: Recent Activity Logging & Performance History
//         -> Data Structure: Circular Queue (Array)
//
// Task 4: At-Risk Learner Priority & Recommendation Engine
//         -> Data Structure: Priority Queue (Linked List)
//
// CSV Flow:
//   learners.csv   -> Task 1
//   activities.csv -> Task 2 -> activity_log.csv
//                            -> Task 3 -> performance.csv
//                                      -> Task 4 -> atrisk.csv
// ============================================================

#include <iostream>
#include <fstream>
#include <string>
using namespace std;

// ============================================================
// ============================================================
//  TASK 1 - LEARNER REGISTRATION & SESSION MANAGEMENT
// ============================================================
// ============================================================

struct Learner {
    string learnerID;
    string name;
    string program;
};

struct Node {
    Learner data;
    Node*   next;
};

struct WaitingQueue {
    Node* front;
    Node* rear;
    int   size;
};

struct SessionQueue {
    Learner data[10];
    int front;
    int rear;
    int size;
};

void initWQ(WaitingQueue& wq) { wq.front = NULL; wq.rear = NULL; wq.size = 0; }
void initSQ(SessionQueue& sq) { sq.front = 0; sq.rear = -1; sq.size = 0; }

bool isWQEmpty(WaitingQueue& wq) { return wq.front == NULL; }
bool isSQFull(SessionQueue& sq)  { return sq.size == 10; }
bool isSQEmpty(SessionQueue& sq) { return sq.size == 0; }

void enqueueWQ(WaitingQueue& wq, Learner learner) {
    Node* newNode = new Node();
    newNode->data = learner;
    newNode->next = NULL;
    if (wq.rear == NULL) { wq.front = newNode; wq.rear = newNode; }
    else { wq.rear->next = newNode; wq.rear = newNode; }
    wq.size++;
    cout << "  [WAITING] " << learner.learnerID << " - " << learner.name
         << " added to " << learner.program << " waiting queue.\n";
}

Learner dequeueWQ(WaitingQueue& wq) {
    Learner empty = {"", "", ""};
    if (isWQEmpty(wq)) return empty;
    Node* temp = wq.front;
    Learner removed = temp->data;
    wq.front = wq.front->next;
    if (wq.front == NULL) wq.rear = NULL;
    delete temp;
    wq.size--;
    return removed;
}

bool enqueueSQ(SessionQueue& sq, Learner learner) {
    if (isSQFull(sq)) {
        cout << "  [FULL] Session full. " << learner.learnerID << " stays in waiting.\n";
        return false;
    }
    sq.rear = (sq.rear + 1) % 10;
    sq.data[sq.rear] = learner;
    sq.size++;
    cout << "  [SESSION] " << learner.learnerID << " - " << learner.name
         << " joined " << learner.program << " session.\n";
    return true;
}

Learner dequeueSQ(SessionQueue& sq) {
    Learner empty = {"", "", ""};
    if (isSQEmpty(sq)) { cout << "  [ERROR] Session queue is empty.\n"; return empty; }
    Learner removed = sq.data[sq.front];
    sq.front = (sq.front + 1) % 10;
    sq.size--;
    cout << "  [EXIT] " << removed.learnerID << " - " << removed.name << " exited.\n";
    return removed;
}

void displayWQ(WaitingQueue& wq, string prog) {
    if (isWQEmpty(wq)) { cout << "    [" << prog << " Waiting: empty]\n"; return; }
    cout << "    [" << prog << " Waiting: " << wq.size << " learner(s)]\n";
    Node* curr = wq.front; int num = 1;
    while (curr != NULL) {
        cout << "      " << num++ << ". " << curr->data.learnerID << " - " << curr->data.name << "\n";
        curr = curr->next;
    }
}

void displaySQ(SessionQueue& sq, string prog) {
    if (isSQEmpty(sq)) { cout << "    [" << prog << " Session: empty]\n"; return; }
    cout << "    [" << prog << " Session: " << sq.size << "/10]\n";
    for (int i = 0; i < sq.size; i++) {
        int idx = (sq.front + i) % 10;
        cout << "      " << i + 1 << ". " << sq.data[idx].learnerID << " - " << sq.data[idx].name << "\n";
    }
}

int getProgIndex(string prog) {
    if (prog == "CS" || prog == "cs") return 0;
    if (prog == "SE" || prog == "se") return 1;
    if (prog == "IT" || prog == "it") return 2;
    return -1;
}

string progNames[3] = {"CS", "SE", "IT"};

void displayAllT1(WaitingQueue wq[], SessionQueue sq[]) {
    cout << "\n  ============================================\n";
    cout << "   Task 1 - System Status\n";
    cout << "  ============================================\n";
    for (int i = 0; i < 3; i++) {
        cout << "\n  >> " << progNames[i] << " Program\n";
        displaySQ(sq[i], progNames[i]);
        displayWQ(wq[i], progNames[i]);
    }
}

void loadLearnersCSV(WaitingQueue wq[], SessionQueue sq[]) {
    ifstream file("learners.csv");
    if (!file.is_open()) { cout << "  [ERROR] learners.csv not found.\n"; return; }
    string line;
    getline(file, line);
    int count = 0;
    while (getline(file, line)) {
        if (!line.empty() && line.back() == '\r') line.pop_back();
        Learner l; string token; int col = 0;
        for (int i = 0; i <= (int)line.size(); i++) {
            char c = (i < (int)line.size()) ? line[i] : ',';
            if (c == ',') {
                if      (col == 0) l.learnerID = token;
                else if (col == 1) l.name      = token;
                else if (col == 2) l.program   = token;
                token = ""; col++;
            } else token += c;
        }
        int idx = getProgIndex(l.program);
        if (idx == -1) continue;
        if (!enqueueSQ(sq[idx], l)) enqueueWQ(wq[idx], l);
        count++;
    }
    file.close();
    cout << "  [LOAD] " << count << " learners loaded from learners.csv\n";
}

void runTask1() {
    WaitingQueue wq[3];
    SessionQueue sq[3];
    for (int i = 0; i < 3; i++) { initWQ(wq[i]); initSQ(sq[i]); }

    cout << "\n  =====================================================\n";
    cout << "   TASK 1: Learner Registration & Session Management\n";
    cout << "   Waiting Queue: Linked List | Session Queue: Circular Array\n";
    cout << "  =====================================================\n";
    cout << "\n  [AUTO-LOAD] Loading learners from learners.csv...\n";
    loadLearnersCSV(wq, sq);

    int choice;
    do {
        cout << "\n  ---- TASK 1 MENU ----\n";
        cout << "  [1] Register New Learner\n";
        cout << "  [2] Join Session (Waiting -> Session)\n";
        cout << "  [3] Exit Session\n";
        cout << "  [4] Display All Queues\n";
        cout << "  [5] Display by Program\n";
        cout << "  [0] Back to Main Menu\n";
        cout << "  Choice: ";
        cin >> choice; cin.ignore();

        if (choice == 1) {
            Learner l;
            cout << "\n  Learner ID        : "; getline(cin, l.learnerID);
            cout << "  Name              : "; getline(cin, l.name);
            cout << "  Program (CS/SE/IT): "; getline(cin, l.program);
            int idx = getProgIndex(l.program);
            if (idx == -1) cout << "  [ERROR] Invalid program.\n";
            else { enqueueWQ(wq[idx], l); cout << "  [INFO] Use [2] to move into session.\n"; }
        } else if (choice == 2) {
            string prog; cout << "\n  Program (CS/SE/IT): "; getline(cin, prog);
            int idx = getProgIndex(prog);
            if (idx == -1) cout << "  [ERROR] Invalid program.\n";
            else if (isWQEmpty(wq[idx])) cout << "  [INFO] No learners waiting for " << prog << ".\n";
            else { Learner next = dequeueWQ(wq[idx]); enqueueSQ(sq[idx], next); }
        } else if (choice == 3) {
            string prog; cout << "\n  Program (CS/SE/IT): "; getline(cin, prog);
            int idx = getProgIndex(prog);
            if (idx == -1) cout << "  [ERROR] Invalid program.\n";
            else {
                Learner exited = dequeueSQ(sq[idx]);
                if (exited.learnerID != "" && !isWQEmpty(wq[idx])) {
                    Learner next = dequeueWQ(wq[idx]);
                    enqueueSQ(sq[idx], next);
                    cout << "  [AUTO] Next waiting learner moved into session.\n";
                }
            }
        } else if (choice == 4) {
            displayAllT1(wq, sq);
        } else if (choice == 5) {
            string prog; cout << "\n  Program (CS/SE/IT): "; getline(cin, prog);
            int idx = getProgIndex(prog);
            if (idx == -1) cout << "  [ERROR] Invalid program.\n";
            else { displaySQ(sq[idx], prog); displayWQ(wq[idx], prog); }
        } else if (choice != 0) cout << "  [ERROR] Invalid choice.\n";
    } while (choice != 0);

    for (int i = 0; i < 3; i++) while (!isWQEmpty(wq[i])) dequeueWQ(wq[i]);
}

// ============================================================
// ============================================================
//  TASK 2 - ACTIVITY NAVIGATION & SESSION FLOW
// ============================================================
// ============================================================

struct Activity {
    string activityID;
    string learnerID;
    string topic;
    int    score;
    string difficulty;
    string status;
};

struct StackNode {
    Activity data;
    StackNode* next;
};

struct ActivityStack {
    StackNode* top;
    int size;
};

void initStack(ActivityStack& s) { s.top = NULL; s.size = 0; }
bool isStackEmpty(ActivityStack& s) { return s.top == NULL; }

void push(ActivityStack& s, Activity act) {
    StackNode* newNode = new StackNode();
    newNode->data = act; newNode->next = s.top;
    s.top = newNode; s.size++;
    cout << "  [PUSH] " << act.activityID << " - " << act.topic << " added.\n";
}

Activity pop(ActivityStack& s) {
    Activity empty = {"", "", "", 0, "", ""};
    if (isStackEmpty(s)) { cout << "  [ERROR] Stack is empty.\n"; return empty; }
    StackNode* temp = s.top;
    Activity popped = temp->data;
    s.top = s.top->next; delete temp; s.size--;
    cout << "  [POP] Removed: " << popped.activityID << " - " << popped.topic << "\n";
    return popped;
}

Activity peekStack(ActivityStack& s) {
    Activity empty = {"", "", "", 0, "", ""};
    if (isStackEmpty(s)) { cout << "  [ERROR] Stack is empty.\n"; return empty; }
    return s.top->data;
}

void displayStack(ActivityStack& s) {
    if (isStackEmpty(s)) { cout << "  [No activities]\n"; return; }
    cout << "\n  === Activity History (Top = Most Recent) ===\n";
    cout << "  Total: " << s.size << "\n";
    cout << "  -----------------------------------------\n";
    StackNode* curr = s.top; int num = s.size;
    while (curr != NULL) {
        cout << "  [" << num-- << "] " << curr->data.activityID << " | "
             << curr->data.topic << " | Score: " << curr->data.score
             << " | " << curr->data.difficulty << "\n";
        curr = curr->next;
    }
}

void loadActivitiesCSV(ActivityStack& s) {
    ifstream file("activities.csv");
    if (!file.is_open()) { cout << "  [ERROR] activities.csv not found.\n"; return; }
    string line; getline(file, line);
    int count = 0;
    while (getline(file, line)) {
        if (!line.empty() && line.back() == '\r') line.pop_back();
        Activity act; string token; int col = 0;
        for (int i = 0; i <= (int)line.size(); i++) {
            char c = (i < (int)line.size()) ? line[i] : ',';
            if (c == ',') {
                if      (col == 0) act.activityID = token;
                else if (col == 1) act.learnerID  = token;
                else if (col == 2) act.topic       = token;
                else if (col == 3) act.score       = stoi(token);
                else if (col == 4) act.difficulty  = token;
                else if (col == 5) act.status      = token;
                token = ""; col++;
            } else token += c;
        }
        push(s, act); count++;
    }
    file.close();
    cout << "  [LOAD] " << count << " activities loaded from activities.csv\n";
}

void exportActivityLog(ActivityStack& s) {
    ofstream file("activity_log.csv");
    if (!file.is_open()) { cout << "  [ERROR] Cannot create activity_log.csv\n"; return; }
    file << "ActivityID,LearnerID,Topic,Score,Difficulty,Status\n";
    StackNode* curr = s.top;
    while (curr != NULL) {
        file << curr->data.activityID << "," << curr->data.learnerID << ","
             << curr->data.topic << "," << curr->data.score << ","
             << curr->data.difficulty << "," << curr->data.status << "\n";
        curr = curr->next;
    }
    file.close();
    cout << "  [EXPORT] " << s.size << " activities saved to activity_log.csv\n";
}

void runTask2() {
    ActivityStack sessionStack;
    initStack(sessionStack);

    cout << "\n  =====================================================\n";
    cout << "   TASK 2: Activity Navigation & Session Flow\n";
    cout << "   Data Structure: STACK (Linked List)\n";
    cout << "  =====================================================\n";
    cout << "\n  [AUTO-LOAD] Loading activities from activities.csv...\n";
    loadActivitiesCSV(sessionStack);

    int choice;
    do {
        cout << "\n  ---- TASK 2 MENU ----\n";
        cout << "  [1] Add Next Activity  (PUSH)\n";
        cout << "  [2] Go Back / Undo     (POP)\n";
        cout << "  [3] View Current       (PEEK)\n";
        cout << "  [4] View All History\n";
        cout << "  [5] Update Score\n";
        cout << "  [6] Export to activity_log.csv\n";
        cout << "  [0] Back to Main Menu\n";
        cout << "  Choice: ";
        cin >> choice; cin.ignore();

        if (choice == 1) {
            Activity act;
            cout << "\n  Activity ID   : "; getline(cin, act.activityID);
            cout << "  Learner ID    : "; getline(cin, act.learnerID);
            cout << "  Topic         : "; getline(cin, act.topic);
            cout << "  Difficulty    : "; getline(cin, act.difficulty);
            cout << "  Score (0-100) : "; cin >> act.score; cin.ignore();
            act.status = "Completed";
            push(sessionStack, act);
        } else if (choice == 2) {
            pop(sessionStack);
        } else if (choice == 3) {
            Activity curr = peekStack(sessionStack);
            if (curr.activityID != "") {
                cout << "\n  Current Activity:\n";
                cout << "  ID    : " << curr.activityID << "\n";
                cout << "  Topic : " << curr.topic      << "\n";
                cout << "  Score : " << curr.score      << "\n";
                cout << "  Diff  : " << curr.difficulty << "\n";
            }
        } else if (choice == 4) {
            displayStack(sessionStack);
        } else if (choice == 5) {
            if (isStackEmpty(sessionStack)) cout << "  [ERROR] No activities.\n";
            else {
                int s; cout << "\n  Current: " << sessionStack.top->data.topic << "\n";
                cout << "  New score: "; cin >> s; cin.ignore();
                sessionStack.top->data.score = s;
                cout << "  [UPDATE] Score updated to " << s << "\n";
            }
        } else if (choice == 6) {
            exportActivityLog(sessionStack);
        } else if (choice != 0) cout << "  [ERROR] Invalid choice.\n";
    } while (choice != 0);

    while (!isStackEmpty(sessionStack)) {
        StackNode* temp = sessionStack.top;
        sessionStack.top = sessionStack.top->next;
        delete temp;
    }
}

// ============================================================
// ============================================================
//  TASK 3 - RECENT ACTIVITY LOGGING
// ============================================================
// ============================================================

const int LOG_MAX = 20;

struct ActivityLog {
    string activityID;
    string learnerID;
    string topic;
    int    score;
    string difficulty;
    string status;
};

struct CircularQueue {
    ActivityLog data[LOG_MAX];
    int front, rear, size;
};

void initCQ(CircularQueue& q) { q.front = 0; q.rear = -1; q.size = 0; }
bool isCQEmpty(CircularQueue& q) { return q.size == 0; }
bool isCQFull(CircularQueue& q)  { return q.size == LOG_MAX; }

void enqueue(CircularQueue& q, ActivityLog log) {
    q.rear = (q.rear + 1) % LOG_MAX;
    if (isCQFull(q)) {
        cout << "  [OVERWRITE] Log full. Replacing: '" << q.data[q.rear].activityID << "'\n";
        q.front = (q.front + 1) % LOG_MAX;
    } else q.size++;
    q.data[q.rear] = log;
    cout << "  [LOG] " << log.activityID << " - " << log.topic << " logged.\n";
}

ActivityLog dequeueLog(CircularQueue& q) {
    ActivityLog empty = {"", "", "", 0, "", ""};
    if (isCQEmpty(q)) { cout << "  [ERROR] Log is empty.\n"; return empty; }
    ActivityLog removed = q.data[q.front];
    q.front = (q.front + 1) % LOG_MAX; q.size--;
    cout << "  [DEQUEUE] Removed: " << removed.activityID << "\n";
    return removed;
}

void viewAllLogs(CircularQueue& q) {
    if (isCQEmpty(q)) { cout << "  [No logs]\n"; return; }
    cout << "\n  === All Logs (" << q.size << "/" << LOG_MAX << ") ===\n";
    cout << "  -----------------------------------------\n";
    for (int i = 0; i < q.size; i++) {
        int idx = (q.front + i) % LOG_MAX;
        cout << "  [" << i+1 << "] " << q.data[idx].activityID << " | "
             << q.data[idx].learnerID << " | " << q.data[idx].topic
             << " | Score: " << q.data[idx].score << "\n";
    }
}

void filterByLearner(CircularQueue& q, string lid) {
    if (isCQEmpty(q)) { cout << "  [No logs]\n"; return; }
    cout << "\n  === Logs for " << lid << " ===\n";
    int found = 0;
    for (int i = 0; i < q.size; i++) {
        int idx = (q.front + i) % LOG_MAX;
        if (q.data[idx].learnerID == lid) {
            cout << "  [" << ++found << "] " << q.data[idx].activityID
                 << " | " << q.data[idx].topic
                 << " | Score: " << q.data[idx].score << "\n";
        }
    }
    if (found == 0) cout << "  [No logs for " << lid << "]\n";
    else cout << "  Total: " << found << "\n";
}

void loadActivityLogCSV(CircularQueue& q) {
    ifstream file("activity_log.csv");
    if (!file.is_open()) {
        cout << "  [ERROR] activity_log.csv not found.\n";
        cout << "  [INFO]  Run Task 2 and export first.\n"; return;
    }
    string line; getline(file, line);
    int count = 0;
    while (getline(file, line)) {
        if (!line.empty() && line.back() == '\r') line.pop_back();
        ActivityLog log; string token; int col = 0;
        for (int i = 0; i <= (int)line.size(); i++) {
            char c = (i < (int)line.size()) ? line[i] : ',';
            if (c == ',') {
                if      (col == 0) log.activityID = token;
                else if (col == 1) log.learnerID  = token;
                else if (col == 2) log.topic       = token;
                else if (col == 3) log.score       = stoi(token);
                else if (col == 4) log.difficulty  = token;
                else if (col == 5) log.status      = token;
                token = ""; col++;
            } else token += c;
        }
        enqueue(q, log); count++;
    }
    file.close();
    cout << "  [LOAD] " << count << " logs loaded from activity_log.csv\n";
}

void exportPerformanceCSV(CircularQueue& q) {
    ofstream file("performance.csv");
    if (!file.is_open()) { cout << "  [ERROR] Cannot create performance.csv\n"; return; }
    file << "ActivityID,LearnerID,Topic,Score,Difficulty,Status\n";
    for (int i = 0; i < q.size; i++) {
        int idx = (q.front + i) % LOG_MAX;
        file << q.data[idx].activityID << "," << q.data[idx].learnerID << ","
             << q.data[idx].topic << "," << q.data[idx].score << ","
             << q.data[idx].difficulty << "," << q.data[idx].status << "\n";
    }
    file.close();
    cout << "  [EXPORT] " << q.size << " logs saved to performance.csv\n";
}

void runTask3() {
    CircularQueue logQueue;
    initCQ(logQueue);

    cout << "\n  =====================================================\n";
    cout << "   TASK 3: Recent Activity Logging\n";
    cout << "   Data Structure: CIRCULAR QUEUE (Array, Max=" << LOG_MAX << ")\n";
    cout << "  =====================================================\n";
    cout << "\n  [AUTO-LOAD] Loading logs from activity_log.csv...\n";
    loadActivityLogCSV(logQueue);

    int choice;
    do {
        cout << "\n  ---- TASK 3 MENU ----\n";
        cout << "  [1] Add New Log Entry  (ENQUEUE)\n";
        cout << "  [2] Remove Oldest Log  (DEQUEUE)\n";
        cout << "  [3] View All Logs\n";
        cout << "  [4] Filter by Learner ID\n";
        cout << "  [5] Export to performance.csv\n";
        cout << "  [0] Back to Main Menu\n";
        cout << "  Choice: ";
        cin >> choice; cin.ignore();

        if (choice == 1) {
            ActivityLog log;
            cout << "\n  Activity ID   : "; getline(cin, log.activityID);
            cout << "  Learner ID    : "; getline(cin, log.learnerID);
            cout << "  Topic         : "; getline(cin, log.topic);
            cout << "  Difficulty    : "; getline(cin, log.difficulty);
            cout << "  Score (0-100) : "; cin >> log.score; cin.ignore();
            log.status = "Completed";
            enqueue(logQueue, log);
        } else if (choice == 2) {
            dequeueLog(logQueue);
        } else if (choice == 3) {
            viewAllLogs(logQueue);
        } else if (choice == 4) {
            string id; cout << "\n  Learner ID: "; getline(cin, id);
            filterByLearner(logQueue, id);
        } else if (choice == 5) {
            exportPerformanceCSV(logQueue);
        } else if (choice != 0) cout << "  [ERROR] Invalid choice.\n";
    } while (choice != 0);
}

// ============================================================
// ============================================================
//  TASK 4 - AT-RISK LEARNER PRIORITY & RECOMMENDATION ENGINE
// ============================================================
// ============================================================

struct AtRiskLearner {
    string learnerID;
    string name;
    float  riskScore;
    int    avgScore;
    int    failedAttempts;
    string recommendation;
};

struct PQNode {
    AtRiskLearner data;
    PQNode* next;
};

struct PriorityQueue {
    PQNode* head;
    int size;
};

void initPQ(PriorityQueue& pq) { pq.head = NULL; pq.size = 0; }
bool isPQEmpty(PriorityQueue& pq) { return pq.head == NULL; }

void insertByPriority(PriorityQueue& pq, AtRiskLearner learner) {
    PQNode* newNode = new PQNode();
    newNode->data = learner; newNode->next = NULL;
    if (pq.head == NULL || learner.riskScore > pq.head->data.riskScore) {
        newNode->next = pq.head; pq.head = newNode;
    } else {
        PQNode* curr = pq.head;
        while (curr->next != NULL && curr->next->data.riskScore >= learner.riskScore)
            curr = curr->next;
        newNode->next = curr->next; curr->next = newNode;
    }
    pq.size++;
    cout << "  [INSERT] " << learner.learnerID << " | Risk: " << learner.riskScore
         << " | Avg: " << learner.avgScore << "\n";
}

AtRiskLearner removeHighest(PriorityQueue& pq) {
    AtRiskLearner empty = {"", "", 0, 0, 0, ""};
    if (isPQEmpty(pq)) { cout << "  [ERROR] Priority Queue is empty.\n"; return empty; }
    PQNode* temp = pq.head;
    AtRiskLearner removed = temp->data;
    pq.head = pq.head->next; delete temp; pq.size--;
    cout << "  [REMOVED] " << removed.learnerID << " | Risk: " << removed.riskScore << "\n";
    return removed;
}

void displayPQ(PriorityQueue& pq) {
    if (isPQEmpty(pq)) { cout << "  [No at-risk learners]\n"; return; }
    cout << "\n  === At-Risk Learner Rankings ===\n";
    cout << "  Total: " << pq.size << "\n";
    cout << "  -----------------------------------------\n";
    PQNode* curr = pq.head; int rank = 1;
    while (curr != NULL) {
        cout << "  [Rank " << rank++ << "]\n";
        cout << "      Learner ID      : " << curr->data.learnerID      << "\n";
        cout << "      Name            : " << curr->data.name           << "\n";
        cout << "      Risk Score      : " << curr->data.riskScore      << "\n";
        cout << "      Avg Score       : " << curr->data.avgScore       << "\n";
        cout << "      Failed Attempts : " << curr->data.failedAttempts << "\n";
        cout << "      Recommendation  : " << curr->data.recommendation << "\n";
        cout << "  -----------------------------------------\n";
        curr = curr->next;
    }
}

float calcRisk(int avg, int failed) {
    return (failed * 2.0f) + ((100 - avg) / 10.0f);
}

string getRec(float risk, int avg) {
    if (risk >= 8)  return "URGENT: Get tutor support + repeat all recent topics";
    if (risk >= 5)  return "Retry failed activities + attempt easier difficulty";
    if (avg  < 60)  return "Review topic materials and redo practice exercises";
    return "Keep practicing - you are on the right track";
}

struct LearnerStats {
    string learnerID;
    int totalScore, activityCount, failedAttempts;
};

void loadPerformanceCSV(PriorityQueue& pq) {
    ifstream file("performance.csv");
    if (!file.is_open()) {
        cout << "  [ERROR] performance.csv not found.\n";
        cout << "  [INFO]  Run Task 3 and export first.\n"; return;
    }
    LearnerStats stats[50]; int lCount = 0;
    string line; getline(file, line);
    while (getline(file, line)) {
        if (!line.empty() && line.back() == '\r') line.pop_back();
        string fields[6], token; int col = 0;
        for (int i = 0; i <= (int)line.size(); i++) {
            char c = (i < (int)line.size()) ? line[i] : ',';
            if (c == ',') { fields[col++] = token; token = ""; }
            else token += c;
        }
        string lid = fields[1]; int score = stoi(fields[3]);
        int found = -1;
        for (int i = 0; i < lCount; i++) if (stats[i].learnerID == lid) { found = i; break; }
        if (found == -1) { stats[lCount] = {lid, 0, 0, 0}; found = lCount++; }
        stats[found].totalScore += score;
        stats[found].activityCount++;
        if (score < 50) stats[found].failedAttempts++;
    }
    file.close();
    for (int i = 0; i < lCount; i++) {
        int avg = stats[i].totalScore / stats[i].activityCount;
        float risk = calcRisk(avg, stats[i].failedAttempts);
        AtRiskLearner l;
        l.learnerID = stats[i].learnerID; l.name = "Learner " + stats[i].learnerID;
        l.avgScore = avg; l.failedAttempts = stats[i].failedAttempts;
        l.riskScore = risk; l.recommendation = getRec(risk, avg);
        insertByPriority(pq, l);
    }
    cout << "  [LOAD] " << lCount << " learners analyzed from performance.csv\n";
}

void exportAtRiskCSV(PriorityQueue& pq) {
    ofstream file("atrisk.csv");
    if (!file.is_open()) { cout << "  [ERROR] Cannot create atrisk.csv\n"; return; }
    file << "Rank,LearnerID,Name,RiskScore,AvgScore,FailedAttempts,Recommendation\n";
    PQNode* curr = pq.head; int rank = 1;
    while (curr != NULL) {
        file << rank++ << "," << curr->data.learnerID << "," << curr->data.name << ","
             << curr->data.riskScore << "," << curr->data.avgScore << ","
             << curr->data.failedAttempts << "," << curr->data.recommendation << "\n";
        curr = curr->next;
    }
    file.close();
    cout << "  [EXPORT] " << pq.size << " learners saved to atrisk.csv\n";
}

void runTask4() {
    PriorityQueue pq;
    initPQ(pq);

    cout << "\n  =====================================================\n";
    cout << "   TASK 4: At-Risk Learner Priority Engine\n";
    cout << "   Data Structure: PRIORITY QUEUE (Linked List)\n";
    cout << "  =====================================================\n";
    cout << "\n  [AUTO-LOAD] Analyzing learners from performance.csv...\n";
    loadPerformanceCSV(pq);

    int choice;
    do {
        cout << "\n  ---- TASK 4 MENU ----\n";
        cout << "  [1] Add Learner Manually\n";
        cout << "  [2] Remove Highest Risk Learner\n";
        cout << "  [3] View All At-Risk Learners\n";
        cout << "  [4] Export to atrisk.csv\n";
        cout << "  [0] Back to Main Menu\n";
        cout << "  Choice: ";
        cin >> choice; cin.ignore();

        if (choice == 1) {
            AtRiskLearner l;
            cout << "\n  Learner ID       : "; getline(cin, l.learnerID);
            cout << "  Name             : "; getline(cin, l.name);
            cout << "  Avg Score (0-100): "; cin >> l.avgScore;       cin.ignore();
            cout << "  Failed Attempts  : "; cin >> l.failedAttempts; cin.ignore();
            l.riskScore = calcRisk(l.avgScore, l.failedAttempts);
            l.recommendation = getRec(l.riskScore, l.avgScore);
            cout << "  [CALC] Risk Score    : " << l.riskScore      << "\n";
            cout << "  [CALC] Recommendation: " << l.recommendation << "\n";
            insertByPriority(pq, l);
        } else if (choice == 2) {
            AtRiskLearner removed = removeHighest(pq);
            if (removed.learnerID != "") {
                cout << "  Removed : " << removed.name << "\n";
                cout << "  Action  : " << removed.recommendation << "\n";
            }
        } else if (choice == 3) {
            displayPQ(pq);
        } else if (choice == 4) {
            exportAtRiskCSV(pq);
        } else if (choice != 0) cout << "  [ERROR] Invalid choice.\n";
    } while (choice != 0);

    while (!isPQEmpty(pq)) {
        PQNode* temp = pq.head;
        pq.head = pq.head->next; delete temp;
    }
}

// ============================================================
// ============================================================
//  MAIN MENU
// ============================================================
// ============================================================

int main() {
    cout << "\n  =====================================================\n";
    cout << "   PLAPS - Programming Learning Analytics System\n";
    cout << "  =====================================================\n";
    cout << "   CSV Flow:\n";
    cout << "   learners.csv -> Task 1\n";
    cout << "   activities.csv -> Task 2 -> activity_log.csv\n";
    cout << "   activity_log.csv -> Task 3 -> performance.csv\n";
    cout << "   performance.csv -> Task 4 -> atrisk.csv\n";
    cout << "  =====================================================\n";

    int choice;
    do {
        cout << "\n  ========== MAIN MENU ==========\n";
        cout << "  [1] Task 1 - Learner Registration & Session Management\n";
        cout << "  [2] Task 2 - Activity Navigation & Session Flow\n";
        cout << "  [3] Task 3 - Recent Activity Logging\n";
        cout << "  [4] Task 4 - At-Risk Learner Priority Engine\n";
        cout << "  [0] Exit System\n";
        cout << "  Choice: ";
        cin >> choice; cin.ignore();

        if      (choice == 1) runTask1();
        else if (choice == 2) runTask2();
        else if (choice == 3) runTask3();
        else if (choice == 4) runTask4();
        else if (choice == 0) cout << "\n  [EXIT] PLAPS System closed. Goodbye!\n\n";
        else cout << "  [ERROR] Invalid choice.\n";

    } while (choice != 0);

    return 0;
}