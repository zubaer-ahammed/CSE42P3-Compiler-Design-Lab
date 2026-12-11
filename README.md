# CSE42P3 Compiler Design Lab

Lab reports and C programs for CSE42P3 Compiler Design Lab, B.Sc. in Computer Science and Engineering, School of Science and Technology, Bangladesh Open University.

| Folder | Experiment | Programs |
|---|---|---|
| `Lab Report 01` | Design of a lexical analyser in C | `lexical_analyzer.c` (input: `input.txt`) |
| `Lab Report 02` | Identifying whether a given line is a comment | `comment_check.c`, exercise `find_slash.c` (input: `sample.c`) |
| `Lab Report 03` | Recognising strings under `a`, `a*`, `a*b+` and `abb` | `recognize_strings.c`, exercise `string_type.c` |

Each folder has the report as `.docx` and `.pdf`, plus the output screenshots.

## Build and run

Any C compiler works. For example:

```bash
cd "Lab Report 01"
gcc -o lexical_analyzer lexical_analyzer.c
./lexical_analyzer input.txt
```

The programs in Lab Reports 02 and 03 read lines from the keyboard. Type `exit` to stop them.
