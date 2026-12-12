# Lab 06 — NTFS file-system investigation

## Engineering investigation

DiskExplorer and Windows tools inspect partitions, the MFT, nonresident data and allocation extents. The report records 512-byte sectors, 4096-byte clusters and four extents totaling 144 clusters for a 588894-byte test file. After shrinking to 43 bytes, allocation decreased to one cluster; previously allocated test text remained readable.

## Conceptual architecture

```mermaid
flowchart LR
 A[Test file] --> B[MFT record]
 B --> C[Nonresident DATA attribute]
 C --> D[Cluster run list]
 D --> E[Disk extents]
```

## Laboratory documentation and implementation

[View the laboratory report (PDF)](Lab-Report.pdf) for the original experimental record.



[Back to portfolio](../README.md)
