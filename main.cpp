/*
 * 2022 FIFA World Cup Qatar - Stats Analyzer
 * Author: Mohammed Nasrallah
 * Description: Reads real 2022 FIFA World Cup group stage data from a CSV file,
 *              processes team statistics using parallel arrays, and generates
 *              a full analysis report using file I/O.
 *
 * Concepts used: File I/O, parallel arrays, functions, loops, selection statements
 */

#include <iostream>
#include <fstream>
#include <string>
#include <iomanip>
using namespace std;

// ── Constants ──────────────────────────────────────────────────────────────────
const int MAX_TEAMS = 32;
const string INPUT_FILE  = "wc2022_data.csv";
const string OUTPUT_FILE = "wc2022_report.txt";

// ── Prototypes ─────────────────────────────────────────────────────────────────
int  loadData(string teams[], string groups[], string confs[],
              int played[], int wins[], int draws[], int losses[],
              int scored[], int conceded[], int points[], int advanced[]);

void printDivider(ofstream &out, int width);
void printHeader(ofstream &out);

int  findTopScorer(string teams[], int scored[], int size);
int  findBestDefense(string teams[], int conceded[], int size);
int  findMostPoints(string teams[], int points[], int size);
int  totalGoals(int scored[], int size);

void reportTopScorers(ofstream &out, string teams[], string groups[],
                      string confs[], int scored[], int size, int n);
void reportBestDefense(ofstream &out, string teams[], string groups[],
                       string confs[], int conceded[], int size, int n);
void reportGroupStandings(ofstream &out, string teams[], string groups[],
                          int wins[], int draws[], int losses[],
                          int scored[], int conceded[], int points[],
                          int advanced[], int size);
void reportConfederation(ofstream &out, string teams[], string confs[],
                         int points[], int scored[], int wins[],
                         int advanced[], int size);
void reportUnbeaten(ofstream &out, string teams[], string groups[],
                    int wins[], int draws[], int points[],
                    int losses[], int size);
void reportKeyStat(ofstream &out, string teams[], string groups[],
                   int scored[], int conceded[], int points[],
                   int advanced[], int size);

// ── Main ───────────────────────────────────────────────────────────────────────
int main()
{
    // Parallel arrays — one index = one team
    string teams[MAX_TEAMS];
    string groups[MAX_TEAMS];
    string confs[MAX_TEAMS];
    int played[MAX_TEAMS]    = {};
    int wins[MAX_TEAMS]      = {};
    int draws[MAX_TEAMS]     = {};
    int losses[MAX_TEAMS]    = {};
    int scored[MAX_TEAMS]    = {};
    int conceded[MAX_TEAMS]  = {};
    int points[MAX_TEAMS]    = {};
    int advanced[MAX_TEAMS]  = {};

    // Load data from CSV
    cout << "2022 FIFA World Cup Qatar — Stats Analyzer\n";
    cout << "============================================\n";
    cout << "Loading data from " << INPUT_FILE << "...\n";

    int size = loadData(teams, groups, confs, played, wins, draws,
                        losses, scored, conceded, points, advanced);

    if (size == 0)
    {
        cout << "Error: Could not open " << INPUT_FILE << "\n";
        return 1;
    }

    cout << "Loaded " << size << " teams successfully.\n";

    // Quick terminal summary
    int topIdx  = findTopScorer(teams, scored, size);
    int defIdx  = findBestDefense(teams, conceded, size);
    int ptsIdx  = findMostPoints(teams, points, size);
    int total   = totalGoals(scored, size);

    cout << "\nKey Stats:\n";
    cout << "  Total goals scored : " << total << "\n";
    cout << "  Top scoring team   : " << teams[topIdx] << " (" << scored[topIdx] << " goals)\n";
    cout << "  Best defense       : " << teams[defIdx] << " (" << conceded[defIdx] << " conceded)\n";
    cout << "  Most points        : " << teams[ptsIdx] << " (" << points[ptsIdx] << " pts)\n";

    // Open output file
    ofstream outFile;
    outFile.open(OUTPUT_FILE);
    if (!outFile)
    {
        cout << "Error: Could not open output file.\n";
        return 1;
    }

    // Write report
    cout << "\nGenerating report...\n";
    printHeader(outFile);
    reportKeyStat(outFile, teams, groups, scored, conceded, points, advanced, size);
    reportTopScorers(outFile, teams, groups, confs, scored, size, 5);
    reportBestDefense(outFile, teams, groups, confs, conceded, size, 5);
    reportUnbeaten(outFile, teams, groups, wins, draws, points, losses, size);
    reportConfederation(outFile, teams, confs, points, scored, wins, advanced, size);
    reportGroupStandings(outFile, teams, groups, wins, draws, losses,
                         scored, conceded, points, advanced, size);

    outFile.close();
    cout << "Report saved to " << OUTPUT_FILE << "\n";
    cout << "============================================\n";
    cout << "Done!\n";

    return 0;
}

// ── Load Data ──────────────────────────────────────────────────────────────────
int loadData(string teams[], string groups[], string confs[],
             int played[], int wins[], int draws[], int losses[],
             int scored[], int conceded[], int points[], int advanced[])
{
    ifstream inFile;
    inFile.open(INPUT_FILE);
    if (!inFile) return 0;

    int i = 0;
    while (i < MAX_TEAMS && !inFile.eof())
    {
        // Each line: team,group,conf,played,wins,draws,losses,scored,conceded,points,advanced
        string line = "";
        getline(inFile, line);
        if (line.empty()) continue;

        // Parse CSV manually using split on comma
        int field = 0;
        string token = "";
        for (int c = 0; c <= (int)line.length(); c++)
        {
            if (c == (int)line.length() || line[c] == ',')
            {
                if      (field == 0)  teams[i]     = token;
                else if (field == 1)  groups[i]    = token;
                else if (field == 2)  confs[i]     = token;
                else if (field == 3)  played[i]    = stoi(token);
                else if (field == 4)  wins[i]      = stoi(token);
                else if (field == 5)  draws[i]     = stoi(token);
                else if (field == 6)  losses[i]    = stoi(token);
                else if (field == 7)  scored[i]    = stoi(token);
                else if (field == 8)  conceded[i]  = stoi(token);
                else if (field == 9)  points[i]    = stoi(token);
                else if (field == 10) advanced[i]  = stoi(token);
                token = "";
                field++;
            }
            else
            {
                token += line[c];
            }
        }
        i++;
    }

    inFile.close();
    return i;
}

// ── Utility ────────────────────────────────────────────────────────────────────
void printDivider(ofstream &out, int width)
{
    for (int i = 0; i < width; i++) out << "-";
    out << "\n";
}

void printHeader(ofstream &out)
{
    out << "=================================================================\n";
    out << "   2022 FIFA WORLD CUP QATAR — GROUP STAGE ANALYSIS REPORT\n";
    out << "   Author: Mohammed Nasrallah\n";
    out << "=================================================================\n\n";
}

int findTopScorer(string teams[], int scored[], int size)
{
    int maxIdx = 0;
    for (int i = 1; i < size; i++)
        if (scored[i] > scored[maxIdx]) maxIdx = i;
    return maxIdx;
}

int findBestDefense(string teams[], int conceded[], int size)
{
    int minIdx = 0;
    for (int i = 1; i < size; i++)
        if (conceded[i] < conceded[minIdx]) minIdx = i;
    return minIdx;
}

int findMostPoints(string teams[], int points[], int size)
{
    int maxIdx = 0;
    for (int i = 1; i < size; i++)
        if (points[i] > points[maxIdx]) maxIdx = i;
    return maxIdx;
}

int totalGoals(int scored[], int size)
{
    int total = 0;
    for (int i = 0; i < size; i++) total += scored[i];
    return total;
}

// ── Report Sections ────────────────────────────────────────────────────────────
void reportKeyStat(ofstream &out, string teams[], string groups[],
                   int scored[], int conceded[], int points[],
                   int advanced[], int size)
{
    out << "KEY STATISTICS\n";
    printDivider(out, 50);
    out << "  Total goals scored  : " << totalGoals(scored, size) << "\n";
    out << "  Teams in tournament : " << size << "\n";
    out << "  Groups              : 8 (A - H)\n";
    out << "  Teams advanced      : 16\n";

    int topIdx = findTopScorer(teams, scored, size);
    int defIdx = findBestDefense(teams, conceded, size);
    int ptsIdx = findMostPoints(teams, points, size);

    out << "  Top scoring team    : " << teams[topIdx]
        << " (" << scored[topIdx] << " goals, Group " << groups[topIdx] << ")\n";
    out << "  Best defense        : " << teams[defIdx]
        << " (" << conceded[defIdx] << " conceded, Group " << groups[defIdx] << ")\n";
    out << "  Most points         : " << teams[ptsIdx]
        << " (" << points[ptsIdx] << " pts, Group " << groups[ptsIdx] << ")\n\n";
}

void reportTopScorers(ofstream &out, string teams[], string groups[],
                      string confs[], int scored[], int size, int n)
{
    out << "TOP " << n << " TEAMS BY GOALS SCORED\n";
    printDivider(out, 50);
    out << left << setw(18) << "Team"
        << setw(8)  << "Group"
        << setw(14) << "Confederation"
        << "Goals\n";
    printDivider(out, 50);

    // Simple selection sort to find top n
    bool used[MAX_TEAMS] = {};
    for (int rank = 0; rank < n; rank++)
    {
        int maxIdx = -1;
        for (int i = 0; i < size; i++)
        {
            if (!used[i] && (maxIdx == -1 || scored[i] > scored[maxIdx]))
                maxIdx = i;
        }
        if (maxIdx != -1)
        {
            out << left << setw(18) << teams[maxIdx]
                << setw(8)  << groups[maxIdx]
                << setw(14) << confs[maxIdx]
                << scored[maxIdx] << "\n";
            used[maxIdx] = true;
        }
    }
    out << "\n";
}

void reportBestDefense(ofstream &out, string teams[], string groups[],
                       string confs[], int conceded[], int size, int n)
{
    out << "TOP " << n << " TEAMS BY FEWEST GOALS CONCEDED\n";
    printDivider(out, 50);
    out << left << setw(18) << "Team"
        << setw(8)  << "Group"
        << setw(14) << "Confederation"
        << "Conceded\n";
    printDivider(out, 50);

    bool used[MAX_TEAMS] = {};
    for (int rank = 0; rank < n; rank++)
    {
        int minIdx = -1;
        for (int i = 0; i < size; i++)
        {
            if (!used[i] && (minIdx == -1 || conceded[i] < conceded[minIdx]))
                minIdx = i;
        }
        if (minIdx != -1)
        {
            out << left << setw(18) << teams[minIdx]
                << setw(8)  << groups[minIdx]
                << setw(14) << confs[minIdx]
                << conceded[minIdx] << "\n";
            used[minIdx] = true;
        }
    }
    out << "\n";
}

void reportUnbeaten(ofstream &out, string teams[], string groups[],
                    int wins[], int draws[], int points[],
                    int losses[], int size)
{
    out << "UNBEATEN TEAMS IN GROUP STAGE\n";
    printDivider(out, 50);
    out << left << setw(18) << "Team"
        << setw(8) << "Group"
        << setw(6) << "Wins"
        << setw(8) << "Draws"
        << "Points\n";
    printDivider(out, 50);

    for (int i = 0; i < size; i++)
    {
        if (losses[i] == 0)
        {
            out << left << setw(18) << teams[i]
                << setw(8) << groups[i]
                << setw(6) << wins[i]
                << setw(8) << draws[i]
                << points[i] << "\n";
        }
    }
    out << "\n";
}

void reportConfederation(ofstream &out, string teams[], string confs[],
                         int points[], int scored[], int wins[],
                         int advanced[], int size)
{
    out << "CONFEDERATION SUMMARY\n";
    printDivider(out, 65);
    out << left << setw(12) << "Conf"
        << setw(8)  << "Teams"
        << setw(12) << "Advanced"
        << setw(12) << "Avg Points"
        << setw(12) << "Avg Goals"
        << "Total Wins\n";
    printDivider(out, 65);

    string confList[5] = {"UEFA", "CONMEBOL", "CONCACAF", "CAF", "AFC"};

    for (int c = 0; c < 5; c++)
    {
        int count = 0, totalPts = 0, totalGoals = 0, totalWins = 0, totalAdv = 0;
        for (int i = 0; i < size; i++)
        {
            if (confs[i] == confList[c])
            {
                count++;
                totalPts   += points[i];
                totalGoals += scored[i];
                totalWins  += wins[i];
                totalAdv   += advanced[i];
            }
        }
        if (count > 0)
        {
            out << left << setw(12) << confList[c]
                << setw(8)  << count
                << setw(12) << totalAdv
                << setw(12) << fixed << setprecision(2) << (double)totalPts / count
                << setw(12) << fixed << setprecision(2) << (double)totalGoals / count
                << totalWins << "\n";
        }
    }
    out << "\n";
}

void reportGroupStandings(ofstream &out, string teams[], string groups[],
                          int wins[], int draws[], int losses[],
                          int scored[], int conceded[], int points[],
                          int advanced[], int size)
{
    out << "GROUP STANDINGS\n";
    printDivider(out, 65);

    string groupList[8] = {"A","B","C","D","E","F","G","H"};

    for (int g = 0; g < 8; g++)
    {
        out << "\nGroup " << groupList[g] << ":\n";
        out << left << setw(16) << "Team"
            << setw(5) << "W"
            << setw(5) << "D"
            << setw(5) << "L"
            << setw(5) << "GF"
            << setw(5) << "GA"
            << setw(5) << "GD"
            << setw(5) << "Pts"
            << "Adv\n";
        printDivider(out, 55);

        // Print teams in this group sorted by points then goal diff
        bool printed[MAX_TEAMS] = {};
        for (int rank = 0; rank < 4; rank++)
        {
            int bestIdx = -1;
            for (int i = 0; i < size; i++)
            {
                if (!printed[i] && groups[i] == groupList[g])
                {
                    if (bestIdx == -1 ||
                        points[i] > points[bestIdx] ||
                        (points[i] == points[bestIdx] &&
                         (scored[i] - conceded[i]) > (scored[bestIdx] - conceded[bestIdx])))
                    {
                        bestIdx = i;
                    }
                }
            }
            if (bestIdx != -1)
            {
                int gd = scored[bestIdx] - conceded[bestIdx];
                out << left << setw(16) << teams[bestIdx]
                    << setw(5) << wins[bestIdx]
                    << setw(5) << draws[bestIdx]
                    << setw(5) << losses[bestIdx]
                    << setw(5) << scored[bestIdx]
                    << setw(5) << conceded[bestIdx]
                    << setw(5) << gd
                    << setw(5) << points[bestIdx]
                    << (advanced[bestIdx] ? "✓" : "") << "\n";
                printed[bestIdx] = true;
            }
        }
    }
    out << "\n";
}
