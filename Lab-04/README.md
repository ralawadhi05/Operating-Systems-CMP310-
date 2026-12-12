# Lab 04 — CPU scheduling and context switches

## Engineering investigation

Ubuntu pidstat measurements compare sleeping and busy-loop processes. The report observes roughly one voluntary switch per second for the sleeping workload and 2–9 involuntary switches per second for the CPU-bound workload. Up to four busy processes each achieved approximately 100% CPU and 0% wait on the reported 16-logical-CPU system.

## Conceptual architecture

```mermaid
flowchart LR
 A[Running] -->|sleep| B[Waiting]
 B --> C[Ready]
 A -->|Preemption| C
 C -->|Dispatch| A
```

## Laboratory documentation and implementation

[View the laboratory report (PDF)](Lab-Report.pdf) for the original experimental record.

- [cpu_bound.c](src/cpu_bound.c)
- [io_bound.c](src/io_bound.c)

[Back to portfolio](../README.md)
