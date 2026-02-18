#include <iostream>
#include <fstream>
#include <vector>
#include <sstream>
#include <ctime>

using namespace std;

const string TASK_FILE_PATH = "../filename.txt";

struct Task {
    int Id;
    string Name;
    string Description;
    string CreationTime;
    bool IsCompleted;
};

string getTodayDate() {
    time_t now = time(0);  // Get actual time
    tm* local = localtime(&now);  // Convert to lacla time

    char buffer[11];  // Buffer for "YYYY-MM-DD\0"
    strftime(buffer, 11, "%Y-%m-%d", local);

    return string(buffer);
}

void printHelp() {
    cout << "=== TODO - Task Manager ===" << endl;
    cout << endl;
    cout << "Usage: todo <command> [arguments]" << endl;
    cout << endl;
    cout << "Commands:" << endl;
    cout << "  add <name> <description>  - Add a new task" << endl;
    cout << "  list                      - List all tasks" << endl;
    cout << "  complete <id>             - Mark task as completed" << endl;
    cout << "  remove <id>               - Remove a task" << endl;
    cout << "  help                      - Show this help message" << endl;
    cout << endl;
    cout << "Examples:" << endl;
    cout << "  todo add \"Buy milk\" \"Get 2 liters from store\"" << endl;
    cout << "  todo list" << endl;
    cout << "  todo complete 1" << endl;
    cout << "  todo remove 2" << endl;
}


int main(int argc, char* argv[]) {
    // Check if a command is provided
    if (argc < 2) {
        printHelp();
        return 1;
    }

    // Read file with tasks
    string FileContent;
    vector<Task> Tasks;

    ifstream File(TASK_FILE_PATH);
    if (!File.is_open()) {
        // If file doesn't exist, create it
        ofstream CreateFile(TASK_FILE_PATH);
        CreateFile.close();
    }

    while (getline(File, FileContent)) {

        // Split the line into parts using '|' as a delimiter
        stringstream ss(FileContent);
        string parts[5];
        int index = 0;

        while (getline(ss, parts[index], '|')) {
            index++;
        };

        // Create a Task object
        Task SingleTask;
        SingleTask.Id = stoi(parts[0]);
        SingleTask.Name = parts[1];
        SingleTask.Description = parts[2];
        SingleTask.CreationTime = parts[3];
        SingleTask.IsCompleted = (parts[4] == "1");

        // Add the Task to the vector
        Tasks.push_back(SingleTask);
    }
    File.close();

    // Check the command and execute the corresponding action
    if (argv[1] == string("add")) {

        // Check if task name and description are provided
        if (argc < 4) {
            cout << "Usage: " << argv[0] << " add <task_name> <description>" << endl;
            return 1;
        }

        int maxId = 0;
        for (const Task& task : Tasks) {
            if (task.Id > maxId) {
                maxId = task.Id;
            }
        }

        //Create new task
        Task NewTask;
        NewTask.Id = maxId + 1;
        NewTask.Name = argv[2];
        NewTask.Description = argv[3];
        NewTask.CreationTime = getTodayDate();
        NewTask.IsCompleted = false;

        // Add the new task to the vector
        Tasks.push_back(NewTask);
    }

    // List all tasks
    else if (argv[1] == string("list")) {
        for (Task &task : Tasks) {
            cout << task.Id << " " << task.Name << " " << task.Description << " " << task.CreationTime << " " << (task.IsCompleted ? "completed" : "in progress") << endl;
        }
    }

    // Mark a task as completed
    else if (argv[1] == string("complete")) {
        if (argc < 3) {
            cout << "Usage: " << argv[0] << " complete <task_id>" << endl;
            return 1;
        }

        // Find the task with the given ID and mark it as completed
        int IdToComplete = stoi(argv[2]);
        bool found = false;

        for (Task &task : Tasks) {
            if (task.Id == IdToComplete) {
                task.IsCompleted = true;
                found = true;
                cout << "Task " << IdToComplete << " marked as completed!" << endl;
                break;
            }
        }

        if (!found) {
            cout << "Task with ID " << IdToComplete << " not found!" << endl;
        }
    }

    // Remove a task
    else if (argv[1] == string("remove")) {
        if (argc < 3) {
            cout << "Usage: " << argv[0] << " remove <task_id>" << endl;
            return 1;
        }

        // Find the task with the given ID and remove it from the vector
        int TaskIdToRemove = stoi(argv[2]);
        bool found = false;

        for (int i = 0; i < Tasks.size(); i++) {
            if (Tasks[i].Id == TaskIdToRemove) {
                Tasks.erase(Tasks.begin() + i);
                found = true;
                cout << "Task " << TaskIdToRemove << " removed!" << endl;
                break;
            }
        }

        if (!found) {
            cout << "Task with ID " << TaskIdToRemove << " not found!" << endl;
        }
    }

    //
    else if (argv[1] == string("help") || argv[1] == string("--help") || argv[1] == string("-h")) {
        printHelp();
    }

    // Unknown command
    else {
        cout << "Unknown command: " << argv[1] << endl;
    }


    // Write the updated tasks back to the file
    ofstream MyFile(TASK_FILE_PATH);
    if (MyFile.is_open()) {
        for (Task &task : Tasks) {
            MyFile << task.Id << "|" << task.Name << "|" << task.Description << "|" << task.CreationTime << "|" << task.IsCompleted << endl;
        }
    }
    MyFile.close();

    return 0;
}