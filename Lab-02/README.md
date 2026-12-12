# Lab 02 — Unix command shell

## Engineering investigation

C shell using fork(), execl() and wait(). The report records successful execution of ls, date, pwd and whoami in Docker Ubuntu. The shell accepts a single command name and exits on exit.

## Conceptual architecture

```mermaid
flowchart TD
 A[Read command] --> B{Exit?}
 B -->|Yes| C[Terminate]
 B -->|No| D[fork]
 D --> E[Child: execl]
 D --> F[Parent: wait]
 E --> F
 F --> A
```

[Back to portfolio](../README.md)
