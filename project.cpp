#include <iostream>
#include <fstream>
#include <sstream>
#include <vector>
#include <string>
using namespace std;
class EWasteItem
{
protected:
    string name, correctBin, description;
public:
    EWasteItem(string n, string b, string d): name(n), correctBin(b), description(d) {}

    virtual ~EWasteItem() {}  // Virtual destructor for proper cleanup of derived classes
    string getCorrectBin() const
    {
         return correctBin;
    }
    virtual void display() const
    {
        cout << "\nItem: " << name << "\n" << description << endl;
    }
    // Checks if the provided bin matches the correct bin for this item
    bool check(string bin) const
    {
        return bin == correctBin;
    }
};

//hazardous items
class HazardousEWaste : public EWasteItem
{
public:
    HazardousEWaste(string n, string d): EWasteItem(n, "Hazardous", d) {}
};
 //recyclable items
class RecyclableEWaste : public EWasteItem
{
public:
    RecyclableEWaste(string n, string d):EWasteItem(n, "Recyclable", d) {}
};

//general items
class GeneralEWaste : public EWasteItem
{
public:
    GeneralEWaste(string n, string d):EWasteItem(n, "General", d) {}
};

//  quiz question with multiple choice options
class QuizQuestion
{
    string question;           // The question text
    vector<string> options;    // The 4 options
    int correct;               // Index (1-4) of the correct answer

public:
    // Constructor to create a quiz question
    QuizQuestion(string q, vector<string> o, int c):question(q), options(o), correct(c) {}
    void display() const
    {
        cout << "\n" << question << endl;
        for (int i = 0; i < 4; i++)
            cout << i + 1 << ". " << options[i] << endl;
    }

    // Checking the player's answer
    bool check(int ans) const
    {
        return ans == correct;
    }
};
class Player
{
    string name;      // Player's name
    int score = 0;    // Current game score
    int correct = 0;  // Number of correct answers
    int total = 0;    // Total number of questions attempted

public:
    Player(string n) : name(n) {}
    // Adding points to the player's score
    void addScore(int s)
    {
         score += s;
    }
    void correctAns()
    {
         correct++; total++;
    }
    void wrongAns()
    {
         total++;
    }
    int getScore() const
    {
         return score;
    }
    int getCorrect() const
    {
         return correct;
    }
    int getTotal() const
    {
         return total;
    }
    string getName() const
    {
         return name;
    }
    void stats() const
    {
        cout << "\nPlayer: " << name << "\nScore: " << score<< "\nAccuracy: " << (total ? (correct * 100.0 / total) : 0) << "%\n";
    }
};
class EWasteGame
{
    Player player;               // The current player
    vector<EWasteItem*> items;   // List of all e-waste items loaded from file
    vector<QuizQuestion> quiz;   // List of all quiz questions loaded from file
    vector<string> bins = {"Recyclable", "Hazardous", "General"};  // Available disposal bins

    // Helper function to remove whitespace from beginning and end of a string
    string trim(string s)
    {
        int start = 0;
        int end = s.length() - 1;
        while (start <= end && (s[start] == ' ' || s[start] == '\t'))
            start++;
        while (end >= start && (s[end] == ' ' || s[end] == '\t'))
            end--;
        if (start > end) return "";
        return s.substr(start, end - start + 1);
    }

    // Loads e-waste items from a text file into the game
    void loadItems()
    {
        ifstream f("ewaste_items.txt");
        if (!f)
        {
            cout << "file not found!\n";
            return;
        }
        string line;
        while (getline(f, line))
        {
            line = trim(line);
            if (line.empty() || line[0] == '#') continue;

            string t, n, d;  // Type, name, description
            stringstream ss(line);
            // Parse the line using '|' as delimiter
            if (!getline(ss, t, '|')) continue;
            if (!getline(ss, n, '|')) continue;
            if (!getline(ss, d)) continue;
            t = trim(t);
            n = trim(n);
            d = trim(d);
            // Creating the appropriate type of e-waste item based on the type string
            if (t == "Hazardous")
                items.push_back(new HazardousEWaste(n, d));
            else if (t == "Recyclable")
                items.push_back(new RecyclableEWaste(n, d));
            else if (t == "General")
                items.push_back(new GeneralEWaste(n, d));
        }

        if (items.empty())
            cout <<"No e-waste items loaded.\n";
    }
    // Loading quiz questions from a text file into the game
    void loadQuiz()
    {
        ifstream f("ewaste_questions.txt");
        if (!f)
        {
            cout << "Error: ewaste_questions.txt not found!\n";
            return;
        }
        string q, line;
        while (getline(f, q))
        {
            q = trim(q);
            if (q.empty() || q[0] == '#') continue;

            vector<string> o(4);  // Vector to hold the 4 answer options
            bool valid = true;
            // Reading the 4 answer options
            for (int i = 0; i < 4; i++)
            {
                if (!getline(f, o[i]))
                {
                    valid = false;
                    break;
                }
                o[i] = trim(o[i]);
            }

            if (!valid || !getline(f, line)) break;
            line = trim(line);

            int correct;
            try
            {
                correct = stoi(line);  // Convert the correct answer index from string to int
            } catch (...)
            {
                continue;
            }

            // Add the question to the quiz vector
            quiz.emplace_back(q, o, correct);
            getline(f, line);
        }
        if (quiz.empty())
            cout << "Warning: No quiz questions loaded.\n";
    }

public:
    EWasteGame(string n) : player(n)
    {
        loadItems();
        loadQuiz();
    }
    ~EWasteGame()
    {
        for (auto i:items)
            delete i;
    }
    void playDisposal()
    {
        // Present each e-waste item to the player for disposal
        for (auto i:items)
        {
            i->display();
            cout << "\nChoose bin:\n";

            // Display the 3 bin options
            for (int j = 0; j < 3; j++)
                cout << j + 1 << ". " << bins[j] << endl;

            int c;
            cin >> c;  // Getting player's bin choice

            if (c < 1 || c > 3)
            {
                player.wrongAns();
                continue;
            }

            // Check if player chose the correct bin
            if (i->check(bins[c - 1]))
            {
                cout << "Correct!\n";
                player.addScore(10);
                player.correctAns();
            }
            else
            {
                cout << "Wrong! Correct bin: " << i->getCorrectBin() << endl;
                player.addScore(-5);  // Penalty for wrong answer
                player.wrongAns();
            }
        }
    }
    void playQuiz()
    {
        // Present each quiz question to the player
        for (auto &q : quiz)
        {
            q.display();
            int a;
            cin >> a;  // Get player's answer

            if (q.check(a))
            {
                cout << "Correct!\n";
                player.addScore(15);  // Reward for correct answer
                player.correctAns();
            }
            else
            {
                cout << "Wrong!\n";
                player.wrongAns();
            }
        }
    }
    void end()
    {
        player.stats();
        // Appending player's score to the scores file
        ofstream f("ewaste_scores.txt", ios::app);
        f << player.getName() << " " << player.getScore() << endl;
    }
    void start()
    {
        playDisposal();  //  Disposal simulation
        playQuiz();      //  Quiz questions
        end();           //  Show results and save score
    }
};
int main()
{
    cout << "Enter player name: ";
    string name;
    getline(cin, name);

    if (name.empty()) name = "Player";

    EWasteGame game(name);
    game.start();
    return 0;
}
