# Operating System Project

A modular C-based Operating Systems project that demonstrates fundamental OS concepts through practical implementation of CPU scheduling, job management, resource allocation, and deadlock avoidance.

## Overview

This project implements essential Operating System functionalities using the C programming language. It is designed to demonstrate how operating systems manage processes, schedule CPU execution, handle jobs, and allocate system resources efficiently.

The project follows a modular programming approach, separating functionalities into individual source and header files for better organization and maintainability.

## Features & Implementations

### 1. CPU Scheduling
Implementation of CPU scheduling algorithms to understand process execution and scheduling strategies.

- First Come First Serve (FCFS)
- Round Robin Scheduling
- Priority Scheduling

### 2. Resource Allocation
- Implementation of Banker's Algorithm.
- Deadlock avoidance through safe-state evaluation.
- Resource allocation and process management.

### 3. Job Management
- Job-related operations.
- Modular job management implementation.

### 4. Logging
- Separate logging module for project-related operations.

## Technologies Used

| Technology | Purpose |
|---|---|
| C | Core programming language |
| GCC | C compiler |
| Makefile | Build automation |
| Header Files (.h) | Modular code organization |

## Project Structure

```text
Operating-System-Project/
│
├── main.c
├── banker.c
├── banker.h
├── job.c
├── job.h
├── logger.c
├── logger.h
├── scheduling.c
├── scheduling.h
│
├── test_banker.c
├── test_fcfs.c
├── test_job.c
├── test_priority.c
├── test_rr.c
│
├── Makefile
├── README.md
└── .gitignore
```

## How to Build and Run

### Prerequisites
- GCC Compiler
- Make utility

### Steps

1. Clone the repository:

```bash
git clone https://github.com/hasinipaleti/Operating-System-Project.git
```

2. Navigate to the project directory:

```bash
cd Operating-System-Project
```

3. Compile the project:

```bash
make
```

4. Run the generated executable using its name as specified in the Makefile.

## Learning Outcomes

Through this project, the following concepts were explored:

- Implementation of CPU scheduling algorithms.
- Understanding process and job management.
- Understanding resource allocation.
- Applying Banker's Algorithm for deadlock avoidance.
- Modular programming using C.
- Organizing and building multi-file C projects using Makefile

Computer Science and Engineering

---

*An academic project demonstrating practical implementation of fundamental Operating System concepts using C.*
