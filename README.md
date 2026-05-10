[nitcbase-storage-layer-README.md](https://github.com/user-attachments/files/27566608/nitcbase-storage-layer-README.md)
# NITCbase — Storage Layer

> Part of [NITCbase](https://nitcbase.github.io/) — a Relational Database Management System implementation project by NIT Calicut.

## Overview

This repository contains the implementation of the **low-level storage and buffer management layers** of NITCbase — the foundation on which all higher layers of the RDBMS are built. It covers how raw disk blocks are read, organized into records and catalogs, and cached efficiently in memory using LRU replacement.

## System Architecture

NITCbase follows an eight-layer design. This repo implements the bottom-most layers:

```
┌──────────────────────────────┐
│      Frontend Interface      │
│        Schema Layer          │
│        Algebra Layer         │
│      Block Access Layer      │
│         Cache Layer          │
│        B+ Tree Layer         │
├──────────────────────────────┤  ← This repo
│        Buffer Layer          │
│       Physical Layer         │
└──────────────────────────────┘
```

## Branches

| Branch | Stage | Topic | Hours |
|--------|-------|-------|-------|
| `stage2-record-blocks-catalogs` | Stage 2 | Record Blocks and Catalogs | 6 hrs |
| `stage3-disk-buffer` | Stage 3 | The Disk Buffer Manager | 10 hrs |
| `stage3-catalog-cache` | Stage 3 | Catalog Caches | 10 hrs |

## What's Implemented

### Stage 2 — Record Blocks and Catalogs
- Parsing and accessing record blocks on the simulated XFS disk
- Reading and writing relation catalog and attribute catalog blocks
- Understanding the NITCbase disk organization and block structure

### Stage 3 — Disk Buffer and Catalog Caches
- **Buffer Manager** (`StaticBuffer`, `BlockBuffer`): maintains a 32-block in-memory cache of disk blocks with LRU replacement policy
- **Catalog Caches** (`RelCacheTable`, `AttrCacheTable`, `OpenRelTable`): runtime memory structures for open relations, storing relation and attribute metadata for fast access without repeated disk reads

## Key Concepts

- **LRU Buffer Replacement** — least recently used block is evicted when the buffer is full
- **Dirty Page Write-back** — modified blocks are written back to disk before eviction
- **Disk Block Organization** — NITCbase uses a fixed block size with typed blocks (record, index, catalog)

## Tech Stack

- **Language**: C++
- **Concepts**: Buffer Management, LRU Caching, File System Design, Disk I/O

## Reference

- [NITCbase Official Documentation](https://nitcbase.github.io/)
- [Buffer Layer Design](https://nitcbase.github.io/docs/Design/Buffer%20Layer/intro)
- [Cache Layer Design](https://nitcbase.github.io/docs/Design/Cache%20Layer/intro)
