# Lab 03 — POSIX threads and mutexes

## Engineering investigation

Three threads accept numeric input, print the cumulative sum every two seconds and print the product every three seconds. A shared mutex protects updates and termination state; input validation rejects nonfinite or out-of-range results.

## Conceptual architecture

```mermaid
flowchart LR
 A[Input thread] --> M[Mutex protected state]
 M --> B[Sum thread: 2s]
 M --> C[Product thread: 3s]
```

## Laboratory documentation and implementation

[View the laboratory report (PDF)](Lab-Report.pdf) for the original experimental record.

- [homework.c](src/homework.c)

[Back to portfolio](../README.md)
