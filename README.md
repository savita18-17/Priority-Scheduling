# CPU Priority Scheduling Simulator in C

## Operating Systems (1BCS304) – CCA Project

### Project Description
This project implements **Non-Preemptive Priority CPU Scheduling** using the C programming language.

The program simulates CPU scheduling by selecting the process with the highest priority from the available processes. A smaller priority number indicates a higher priority.

Once a process gets the CPU, it continues execution until completion without interruption.

## Features
- Non-Preemptive Priority Scheduling
- Accepts arrival time, burst time, and priority for each process
- Displays process execution order
- Generates a step-by-step scheduling trace
- Displays a Gantt chart
- Calculates completion time (CT)
- Calculates turnaround time (TAT)
- Calculates waiting time (WT)
- Calculates response time (RT)
- Displays average waiting and turnaround times
- Handles CPU idle time
- Handles equal priorities using arrival time and input order
- Validates user input

## Technologies Used
- Programming Language: C
- Standard: ISO C99
- Compiler: GCC
- Operating System: Linux / Windows with GCC

## Scheduling Algorithm
**Algorithm:** Non-Preemptive Priority Scheduling

Rules:
1. Smaller priority number means higher priority.
2. The process with the highest priority among arrived processes is selected.
3. Once started, a process runs until completion.
4. If priorities are equal, the earlier arriving process is selected.
5. If arrival times are also equal, input order is followed.
6. If no process has arrived, the CPU remains idle until the next process arrives.

## Formulas

- Completion Time (CT) = Finish Time
- Turnaround Time (TAT) = CT − Arrival Time
- Waiting Time (WT) = TAT − Burst Time
- Response Time (RT) = First CPU Start Time − Arrival Time

## How to Run

### Compile
```bash
gcc -std=c99 -Wall -Wextra -o priority priority.c
```

### Execute
```bash
./priority
```

On Windows:
```bash
priority.exe
```

## Sample Output

```text
Execution order: P2 -> P5 -> P1 -> P3 -> P4

Average turnaround time = 12.00
Average waiting time    = 8.20
Average response time   = 8.20
Total time = 19
CPU utilization = 100.00%
```

## Project Details

- **College:** Jain College of Engineering, Belagavi
- **Department:** Computer Science and Engineering
- **Course:** Operating Systems (1BCS304)
- **Academic Year:** 2026–2027
- **Semester:** 3
- **Batch Number:** 04

## Team Members

| Sl. No. | Name | USN |
|---|---|---|
| 1 | Savita Digekar | 2JI25CS124 |
| 2 | Sayed Muqeet | 2JI25CS125 |
| 3 | Sashank Sajjan | 2JI25CS126 |
| 4 | Shashikant Jangannavar | 2JI25CS127 |
| 5 | Shivakumar Dalawai | 2JI25CS128 |

## Conclusion

This project demonstrates the working of Non-Preemptive Priority CPU Scheduling in an operating system. It calculates scheduling metrics and displays the execution sequence, helping understand process scheduling and CPU resource management.

---
