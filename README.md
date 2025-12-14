# Process Tree and Alarm Management

**University of Alicante**
Department of Computer Science & Engineering
Course: Operating Systems (Erasmus 2024–2025)
Author: Athanasios Georvasilis

---

## Description

This project implements a C program (`ejec.c`) that creates and manages a process tree using system calls and signals.
The program demonstrates inter-process communication, synchronization, and signal-driven execution.

The structure of the process tree is as follows:

```
ejec
└── A
    └── B
        ├── X
        ├── Y
        └── Z
```

Process **Z** triggers an alarm after a given number of seconds, resumes processes **X** and **Y**, and terminates in sequence.

---

## Compilation and Execution

```bash
# compile
gcc -o ejec ejec.c

# run with a delay (example: 5 seconds)
./ejec 5
```

---

## Program Overview

* **Process ejec:** Root process that creates process A.
* **Process A:** Creates process B.
* **Process B:** Creates X, Y, and Z.
* **Processes X and Y:**

  * Stop their execution using `raise(SIGSTOP)`.
  * Resume when receiving `SIGCONT` after Z finishes.
* **Process Z:**

  * Sets an alarm with `alarm(sec)` and `SIGALRM`.
  * After the alarm, prints a message and exits.
* **Synchronization:**

  * `waitpid()` ensures proper termination order among processes.

---

## Example Output

```
I’m the process ejec: my pid is 1094
I’m the process A: my pid is 1095. My father is 1094
I’m the process B: my pid is 1096. My father is 1095, grandfather 1094
I’m the process Z: my pid is 1099. My father is 1096, grandfather 1095, great-grandfather is 1094
I am Z (PID: 1099) and I die
I am B (PID: 1096) and I die
I am A (PID: 1095) and I die
I am ejec (PID: 1094) and I die
```

---

## Related Files

* `ejec.c` – Source code
* `report.pdf` – Report with process tree diagrams and output screenshots
* `OS-GII-2024-2025-Practice1.pdf` – Practice instructions

---
