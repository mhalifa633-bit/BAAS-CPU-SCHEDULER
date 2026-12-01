
# BAAS CPU SCHEDULER

## Balanced Adaptive Aging Scheduler

### Project Description
BAAS is a proposed CPU scheduling algorithm
developed using the C programming language
for Operating Systems.

### Main Objectives
- Reduce process starvation.
- Improve CPU allocation fairness.
- Adapt CPU time quantum.
- Consider waiting time and priority.

### Scheduling Formula

Score = ((Waiting Time + 1) * 100)
        / (Remaining Time + 1)
        + (Priority * 10)

### Features
- Supports up to 45 processes.
- Adaptive time quantum.
- Process scheduling simulation.
- Gantt chart.
- Waiting time calculation.
- Turnaround time calculation.
- CPU utilization.
- Throughput measurement.

### Programming Language
C

### How to Compile

gcc -std=c11 -Wall -Wextra baas.c -o baas

### How to Run

./baas

### Platform
Kali Linux / Ubuntu / Linux

### Developer
mhalifa633-bit
