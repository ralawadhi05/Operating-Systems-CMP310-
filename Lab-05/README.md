# Lab 05 — Semaphore-based producer-consumer

## Engineering investigation

Single-slot producer-consumer implementations use empty/full semaphores. The multi-worker version adds producer and consumer serialization, with three producers and three consumers and a target sequence of 0–19. The report includes a repeated ten-run output test.

## Conceptual architecture

```mermaid
flowchart LR
 A[Producer] -->|wait empty| B[Shared slot]
 B -->|post full| C[Consumer]
 C -->|post empty| A
```

## Laboratory documentation and implementation

[View the laboratory report (PDF)](Lab-Report.pdf) for the original experimental record.

- [multiple_producer_consumer.c](src/multiple_producer_consumer.c)
- [producer_consumer.c](src/producer_consumer.c)

[Back to portfolio](../README.md)
