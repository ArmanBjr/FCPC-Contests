# FCPC Contests

Reference solutions for the Ferdowsi University Programming Contest at Ferdowsi University of Mashhad.

## Contest archives

| Archive | Contents |
|---|---|
| [2025](2025/) | Four prior contests and two finals rounds. The existing source headers retain their original year metadata. |
| [2026 First Contest](2026/FirstContest/Answers/) | Editorials and C++17 reference solutions for problems A through I. |

### 2026 First Contest

- [Complete answer booklet](2026/FirstContest/Answers/answer.pdf) with a cover and linked contents.
- [All reference code in problem order](2026/FirstContest/Answers/code.txt).
- Individual editorials with PDF and plain-text versions.

| Problem | Editorial |
|---|---|
| A | [PDF](2026/FirstContest/Answers/Editorials/A/answer.pdf) · [Text](2026/FirstContest/Answers/Editorials/A/answer.txt) |
| B | [PDF](2026/FirstContest/Answers/Editorials/B/answer.pdf) · [Text](2026/FirstContest/Answers/Editorials/B/answer.txt) |
| C | [PDF](2026/FirstContest/Answers/Editorials/C/answer.pdf) · [Text](2026/FirstContest/Answers/Editorials/C/answer.txt) |
| D | [PDF](2026/FirstContest/Answers/Editorials/D/answer.pdf) · [Text](2026/FirstContest/Answers/Editorials/D/answer.txt) |
| E | [PDF](2026/FirstContest/Answers/Editorials/E/answer.pdf) · [Text](2026/FirstContest/Answers/Editorials/E/answer.txt) |
| F | [PDF](2026/FirstContest/Answers/Editorials/F/answer.pdf) · [Text](2026/FirstContest/Answers/Editorials/F/answer.txt) |
| G | [PDF](2026/FirstContest/Answers/Editorials/G/answer.pdf) · [Text](2026/FirstContest/Answers/Editorials/G/answer.txt) |
| H | [PDF](2026/FirstContest/Answers/Editorials/H/answer.pdf) · [Text](2026/FirstContest/Answers/Editorials/H/answer.txt) |
| I | [PDF](2026/FirstContest/Answers/Editorials/I/answer.pdf) · [Text](2026/FirstContest/Answers/Editorials/I/answer.txt) |

## Running a solution

Compile each C++ solution separately with a C++17 compiler. Programs read standard input and write standard output.

~~~sh
g++ -std=c++17 -O2 A.cpp -o A
./A < input.txt
~~~

For Python solutions, run the source directly, for example `python E.py < input.txt`.

Contest statements, judge data and event administration files are kept in the local workspace. See [LICENSE](LICENSE) for the repository license.
