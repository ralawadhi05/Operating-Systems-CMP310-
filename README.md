# Operating Systems — CMP310

**C | Linux | POSIX Threads | Synchronization | File Systems**

A systems programming portfolio completed at the American University of Sharjah, Fall 2026. Six laboratory investigations connect operating system concepts with C implementations, process measurements, concurrent programming and storage analysis.

## Laboratory portfolio

| Lab | Engineering focus | Implementation / investigation |
| --- | --- | --- |
| [01](Lab-01/) | Process profiling | CPU-bound vs I/O-bound workloads, kernel and user time |
| [02](Lab-02/) | Process creation | [Unix command shell](Lab-02/src/shell.c) using fork, exec and wait |
| [03](Lab-03/) | Multithreading | [POSIX numeric accumulator](Lab-03/src/homework.c) with mutex protection |
| [04](Lab-04/) | CPU scheduling | [Sleeping workload](Lab-04/src/io_bound.c), [busy workload](Lab-04/src/cpu_bound.c) and pidstat |
| [05](Lab-05/) | Synchronization | [Producer-consumer](Lab-05/src/producer_consumer.c) and [multi-worker version](Lab-05/src/multiple_producer_consumer.c) |
| [06](Lab-06/) | Storage and file systems | NTFS MFT, data attributes, cluster allocation and residual data |

## Systems architecture

```mermaid
flowchart TD
    U[User applications] --> S[System calls]
    S --> K[Operating system kernel]
    K --> P[Process management]
    K --> T[Thread scheduling]
    K --> F[File systems]
    P --> CPU[CPU resources]
    T --> CPU
    F --> D[Disk storage]
```

## Process management and scheduling

The shell implements a process creation and execution cycle: a parent accepts a command, creates a child, and waits for its completion. The laboratory tests include ls, date, pwd and whoami in an Ubuntu Docker environment.

The scheduling experiments use pidstat to examine voluntary and involuntary context switches and CPU utilization.

| Reported measurement | I/O-bound sleeping workload | CPU-bound workload |
| --- | ---: | ---: |
| Voluntary context switches/sec | Approx. 1 | 0 |
| Involuntary context switches/sec | 0 | Approx. 2–9 |

On the reported 16-logical-CPU system, one to four busy processes each used approximately 100% of one logical CPU with 0% observed waiting time.

## Concurrent programming

```mermaid
sequenceDiagram
    participant P as Producer
    participant S as Shared slot
    participant C as Consumer
    P->>P: Wait on empty
    P->>S: Write value
    P->>C: Signal full
    C->>S: Read and print value
    C->>P: Signal empty
```

The POSIX thread exercise uses a shared mutex to coordinate numeric input, cumulative sum and product reporting. The semaphore exercises implement single-slot communication between producer and consumer threads, including a multi-worker design with three producers and three consumers.

## NTFS storage analysis

The file-system investigation examines how logical file contents map to allocated clusters through the Master File Table (MFT).

| Reported property | Before shrinking | After shrinking |
| --- | ---: | ---: |
| Logical file size | 588,894 bytes | 43 bytes |
| Allocated clusters | 144 | 1 |
| Allocated bytes | 589,824 | 4,096 |
| Cluster runs | 4 | 1 |

Previously allocated clusters retained readable test content after the file was shortened, demonstrating that deallocation does not necessarily erase the underlying bytes.

## Build and run

Use GCC on Linux or an Ubuntu Docker container. From the repository root:

```sh
gcc Lab-02/src/shell.c -o shell
./shell

gcc -std=c11 -Wall -Wextra Lab-03/src/homework.c -o homework -pthread
./homework

gcc Lab-05/src/producer_consumer.c -o producer_consumer -pthread
./producer_consumer

gcc Lab-05/src/multiple_producer_consumer.c -o multiple_producer_consumer -pthread
./multiple_producer_consumer
```

Enter q to end the numeric accumulator, or exit to end the shell. The Lab 4 workloads run continuously; stop them after collecting measurements. The busy-loop example is retained as reported; signed integer overflow and compiler optimization are considerations when adapting it for benchmarking.

## Tools and technical skills

**C · GCC · Ubuntu · Docker · POSIX pthreads · Mutexes · Semaphores · pidstat · Windows Disk Management · PowerShell · DiskExplorer · NTFS**

## Academic context

Rouda Alawadhi — Computer Engineering, American University of Sharjah.

All six submitted laboratory reports are represented by technical summaries and explanatory diagrams. C sources are transcribed from the reports with formatting normalized. Measurements reflect the reported experiments, not a new benchmark. Original assessment documents and student identifiers are excluded from this repository.
