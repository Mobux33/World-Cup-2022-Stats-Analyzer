2022 FIFA World Cup Qatar — Stats Analyzer (C++)

A C++ data analysis program that reads real 2022 FIFA World Cup group stage
statistics from a CSV file, processes team data using parallel arrays and
functions, and generates a full analysis report using file I/O.

Author:
Mohammed Nasrallah

Features:
Reads real 2022 World Cup data from CSV using file I/O
Stores 32 teams across 8 groups using parallel arrays
Finds top scorers, best defenses, most points using search functions
Generates group standings sorted by points and goal difference
Summarizes performance by confederation (UEFA, CONMEBOL, CONCACAF, CAF, AFC)
Identifies all unbeaten teams in the group stage
Writes a complete formatted report to an output file

How to Compile and Run:
bashg++ -o wc2022 main.cpp
./wc2022

Terminal: key stats summary
wc2022_report.txt: full analysis report including all group standings,
top scorers, best defenses, confederation summary, and unbeaten teams

Concepts Used:
File I/O (ifstream, ofstream)
Parallel arrays (32 teams, 11 fields each)
User-defined functions with prototypes
Selection sort to rank teams
String parsing to read CSV data
Formatted output with iomanip (setw, setprecision)


Tech Stack:
C++ (compiled with g++)
Standard library: iostream, fstream, string, iomanip
