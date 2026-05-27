#include <iostream>
#include <string>
#include <vector>
using namespace std;

// ================= PROFILE CLASS =================

class profile {

    string name;
    int stdyhrs;
    int streak;
    int fscore;
    int comptask;
    int distcnt;
    int Tstdyhrs;
    string prodLevel;

public:

    profile(string name,
            int stdyhrs,
            int streak,
            int fscore,
            int comptask,
            int distcnt,
            string prodLevel,
            int Tstdyhrs) {

        this->name = name;
        this->stdyhrs = stdyhrs;
        this->streak = streak;
        this->fscore = fscore;
        this->comptask = comptask;
        this->distcnt = distcnt;
        this->Tstdyhrs = Tstdyhrs;
        this->prodLevel = prodLevel;
    }

    void display() {

        cout << "\n========== PROFILE ==========\n";

        cout << "Name: " << name
             << "\nStudy hours: " << stdyhrs
             << "\nFocus score: " << fscore
             << "\nCompleted tasks: " << comptask
             << "\nDistraction count: " << distcnt
             << "\nTotal study hours: " << Tstdyhrs
             << "\nProductivity level: " << prodLevel
             << endl;
    }

    void updStdyHrs() {

        cout << "Enter your study hours: ";
        cin >> stdyhrs;

        if(stdyhrs >= 9 && stdyhrs <= 17) {

            cout << "GOOD LEARNING....\n";

            Tstdyhrs += 2;
        }

        else if(stdyhrs < 0 || stdyhrs >= 18) {

            cout << "INVALID DATA......\n";
        }

        else if(stdyhrs > 5 && stdyhrs < 9) {

            cout << "TRY IMPROVING YOUR STUDY MANAGEMENT.......\n";

            Tstdyhrs++;
        }

        else {

            cout << "BAD MANAGEMENT......\n";
        }
    }

    void updStreak(bool studied) {

        if(studied) {

            streak++;

            cout << "STREAK: " << streak << endl;
        }

        else {

            streak = 0;

            cout << "STREAK RESET...\n";
        }
    }

    void incDist(bool complete) {

        if(complete) {

            fscore++;

            distcnt = 0;

            comptask++;
        }

        else {

            string y;

            cout << "Did you play games or pass time (yes / no): ";

            cin >> y;

            if(y == "yes") {

                fscore = 0;

                distcnt++;

                comptask = 0;
            }

            else {

                fscore = 0;

                distcnt = 0;
            }
        }
    }

    void productivityScore() {

        int p;

        p = comptask + distcnt + fscore + streak + Tstdyhrs;

        if(p >= 0 && p <= 20) {

            prodLevel = "low";

            cout << "YOU ARE NOT PRODUCTIVE...... "
                 << prodLevel << endl;
        }

        else if(p > 20 && p <= 50) {

            prodLevel = "medium";

            cout << "YOU HAVE A DECENT PRODUCTIVITY LEVEL....... "
                 << prodLevel << endl;
        }

        else {

            prodLevel = "high";

            cout << "BRAVO..... "
                 << prodLevel << endl;
        }
    }

    void achievementCheck() {

        cout << "\n========== ACHIEVEMENTS ==========\n";

        if(streak >= 7) {

            cout << "🔥 7-Day Study Streak Unlocked!\n";
        }

        if(Tstdyhrs >= 50) {

            cout << "📚 50 Study Hours Completed!\n";
        }

        if(comptask >= 20) {

            cout << "✅ 20 Tasks Completed!\n";
        }

        if(distcnt == 0) {

            cout << "🎯 Zero Distraction Achievement!\n";
        }
    }
};

// ================= STUDY TASK CLASS =================

class studyTask {

public:

    int id;
    string sub;
    string diff;
    int estTime;
    string priority;
    string compStatus;
    int deadline;
    string focus;
    int sc;

    studyTask(int id,
              string sub,
              string diff,
              int estTime,
              string priority,
              string compStatus,
              int deadline,
              string focus,
              int sc){

        this->id = id;
        this->sub = sub;
        this->diff = diff;
        this->estTime = estTime;
        this->priority = priority;
        this->compStatus = compStatus;
        this->deadline = deadline;
        this->focus = focus;
        this->sc = sc;
    }

    void dispTask() {

        cout << "\n========== TASK ==========\n";

        cout << "Task ID: " << id
             << "\nSubject: " << sub
             << "\nDifficulty: " << diff
             << "\nEstimated Time: " << estTime
             << "\nPriority: " << priority
             << "\nCompletion Status: " << compStatus
             << "\nDeadline: " << deadline
             << "\nFocus Level: " << focus
             << endl;
    }

    void markComplete() {

        string y;

        cout << "Did you complete your Task (yes / no): ";

        cin >> y;

        if(y == "yes") {

            compStatus = "Completed";
        }

        else {

            compStatus = "Pending";
        }
    }

    void updPriority() {

        cout << "Enter the days left for Deadline: ";

        cin >> deadline;

        cout << "Enter the Task Difficulty (low / moderate / high): ";

        cin >> diff;

        if((deadline < 3 && diff == "high") ||
           (diff == "moderate" && compStatus == "Pending")) {

            priority = "high";

            focus = "high";
        }

        else {

            priority = "low";

            focus = "low";
        }

        cout << "PRIORITY: " << priority << endl;

        cout << "FOCUS REQUIRED: " << focus << endl;
    }

    void summary() {

        cout << "\n========== TASK SUMMARY ==========\n";

        cout << "SUBJECT: " << sub
             << "\nPRIORITY: " << priority
             << "\nDEADLINE: " << deadline
             << "\nCOMPLETION STATUS: " << compStatus
             << endl;
    }

    int score() {

        if(((deadline > 3 && deadline <= 10) &&
           (diff == "high" || diff == "moderate")) &&
           compStatus == "Completed") {

            sc += 5;
        }

        else if(((deadline > 10 && deadline <= 20) &&
                (diff == "high" || diff == "moderate")) &&
                compStatus == "Completed") {

            sc += 10;
        }

        else {

            sc = 0;
        }

        cout << "TASK SCORE: " << sc << endl;

        return sc;
    }
};

// ================= NODE CLASS =================

class node {

public:

    studyTask s;

    node* next;

    node(studyTask b) : s(b) {

        next = NULL;
    }
};

// ================= STUDY SYSTEM CLASS =================

class studySystem {

private:

    node* head;
    node* tail;

public:

    studySystem() {

        head = tail = NULL;
    }

    void add(studyTask s) {

        node* newnode = new node(s);

        if(s.priority == "low") {

            if(head == NULL) {

                head = tail = newnode;

                return;
            }

            else {

                tail->next = newnode;

                tail = newnode;
            }
        }

        else {

            if(head == NULL) {

                head = tail = newnode;
            }

            else {

                newnode->next = head;

                head = newnode;
            }
        }
    }

    void del(studyTask s) {

        if(head == NULL) {

            cout << "NO TASKS AVAILABLE...\n";

            return;
        }

        if(head == tail) {

            delete head;

            head = tail = NULL;

            return;
        }

        node* temp = head;

        while(temp->next != tail) {

            temp = temp->next;
        }

        delete tail;

        tail = temp;

        tail->next = NULL;
    }

    int search(int id) {

        node* temp = head;

        int idx = 0;

        while(temp != NULL) {

            if(temp->s.id == id) {

                return idx;
            }

            temp = temp->next;

            idx++;
        }

        return -1;
    }

    void disp() {

        if(head == NULL) {

            cout << "LIST IS EMPTY...\n";

            return;
        }

        node* temp = head;

        while(temp != NULL) {

            temp->s.dispTask();

            temp = temp->next;
        }
    }
};

// ================= MAIN FUNCTION =================

int main() {

    studySystem studySystemObj;

    vector<studyTask> tasks;

    string studentName;

    cout << "Enter Student Name: ";

    getline(cin, studentName);

    profile p(
        studentName,
        0,
        0,
        0,
        0,
        0,
        "low",
        0
    );

    int n;

    cout << "\nEnter number of tasks: ";

    cin >> n;

    // ================= INPUT TASKS =================

    for(int i = 0; i < n; i++) {

        int id;
        string sub;
        string diff;
        int estTime;
        string priority;
        string compStatus;
        int deadline;
        string focus;
        int sc;

        cout << "\n========== ENTER TASK DETAILS ==========\n";

        cout << "Task ID: ";

        cin >> id;

        cout << "Subject: ";

        cin >> sub;

        cout << "Difficulty: ";

        cin >> diff;

        cout << "Estimated Time: ";

        cin >> estTime;

        cout << "Priority: ";

        cin >> priority;

        cout << "Completion Status: ";

        cin >> compStatus;

        cout << "Deadline: ";

        cin >> deadline;

        cout << "Focus Level: ";

        cin >> focus;

        sc = 0;

        studyTask t(
            id,
            sub,
            diff,
            estTime,
            priority,
            compStatus,
            deadline,
            focus,
            sc
        );

        t.updPriority();

        t.markComplete();

        t.score();

        tasks.push_back(t);
    }

    // ================= INSERT TASKS =================

    for(int i = 0; i < tasks.size(); i++) {

        studySystemObj.add(tasks[i]);
    }

    // ================= DISPLAY TASKS =================

    cout << "\n========== ALL TASKS ==========\n";

    studySystemObj.disp();

    // ================= SEARCH TASK =================

    int searchId;

    cout << "\nEnter Task ID to Search: ";

    cin >> searchId;

    int result = studySystemObj.search(searchId);

    if(result != -1) {

        cout << "TASK FOUND AT INDEX: "
             << result << endl;
    }

    else {

        cout << "TASK NOT FOUND...\n";
    }

    // ================= PROFILE OPERATIONS =================

    p.updStdyHrs();

    bool studiedToday;

    cout << "\nDid you study today? (1 = Yes / 0 = No): ";

    cin >> studiedToday;

    p.updStreak(studiedToday);

    bool completed;

    cout << "\nDid you complete today's task? (1 = Yes / 0 = No): ";

    cin >> completed;

    p.incDist(completed);

    p.productivityScore();

    // ================= DISPLAY PROFILE =================

    p.display();

    // ================= ACHIEVEMENTS =================

    p.achievementCheck();

    // ================= DELETE TASK =================

    if(tasks.size() > 0) {

        cout << "\nDeleting one task...\n";

        studySystemObj.del(tasks[0]);

        studySystemObj.disp();
    }

    return 0;
}
