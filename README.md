PLAPS - Programming Learning Analytics & Personalisation System
==============================================================
 
A C++ console-based system that manages learner registration, activity tracking,
performance logging, and at-risk learner detection using core data structures.
 
Overview:
This project simulates a learning management system where learners register,
complete programming activities, and get recommendations based on their performance.
Each task uses a different data structure to handle specific operations.
 
Tasks & Data Structures:
- Task 1 - Learner Registration & Session Management
           Data Structures: Linked List Queue (Waiting) + Circular Array Queue (Session)
           Manages learner registration per program (CS, SE, IT) with a max of 10 per session.
 
- Task 2 - Activity Navigation & Session Flow
           Data Structure: Stack (Linked List)
           Tracks activity history with push/pop/peek operations and exports to CSV.
 
- Task 3 - Recent Activity Logging & Performance History
           Data Structure: Circular Queue (Array, Max=20)
           Logs recent activities and overwrites oldest when full.
 
- Task 4 - At-Risk Learner Priority & Recommendation Engine
           Data Structure: Priority Queue (Linked List)
           Ranks learners by risk score and generates personalized recommendations.
 
CSV Flow:
  learners.csv   -> Task 1
  activities.csv -> Task 2 -> activity_log.csv
                           -> Task 3 -> performance.csv
                                     -> Task 4 -> atrisk.csv
 
CSV Files Required:
  learners.csv   : LearnerID, Name, Program
  activities.csv : ActivityID, LearnerID, Topic, Score, Difficulty, Status
 
How to Compile and Run:
  Step 1 - Make sure g++ is installed:
    g++ --version
 
  Step 2 - Navigate to your project folder:
    cd path\to\your\project
 
  Step 3 - Compile the program:
    g++ main.cpp -o plaps
 
  Step 4 - Run the program:
    ./plaps          (Linux/Mac)
    plaps.exe        (Windows)
 
  Step 5 - Follow the main menu to run each task in order:
    Run Task 1 first, then Task 2, Task 3, and Task 4
    (Each task depends on the CSV output of the previous task)
 
Concepts Used:
- Linked List (Queue and Stack)
- Circular Array Queue
- Priority Queue (sorted linked list)
- File I/O (CSV read and write)
- Dynamic memory allocation (new / delete)
- Struct-based object modeling
