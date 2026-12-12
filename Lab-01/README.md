# Lab 01 — Process profiling

## Engineering investigation

Windows process measurements comparing CPU-bound computation and console-output-heavy C++ workloads. Recorded CPU-bound kernel time remained zero while user time increased; the I/O-bound workload accumulated kernel time faster than user time.

## Conceptual architecture

```mermaid
flowchart LR
 A[CPU-bound workload] --> B[User-mode computation]
 C[I/O-bound workload] --> D[Console output]
 D --> E[Kernel services]
```

## Laboratory documentation and implementation

[View the laboratory report (PDF)](Lab-Report.pdf) for the original experimental record.



[Back to portfolio](../README.md)
