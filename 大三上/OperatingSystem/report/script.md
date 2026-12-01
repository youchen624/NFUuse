# Script

## Slide 1: Title Slide (0:00 – 0:25 | ~25 sec)

​Good morning, everyone. Today, Group 56—陳宥儒 and my partner is 溫禮全—we will present on Operating System File Systems. While secondary storage devices like SSDs and HDDs physically store data as raw sectors and blocks, users interact with named files and folders. Our presentation explores how the operating system bridges this gap from user-level abstractions down to physical disk management.

## Slide 2: Outline (0:25 – 0:50 | ~25 sec)

We have structured our talk into four key areas. First, we will examine the file system interface, covering file concepts, directory structures, and access control. Second, we will look at the layered implementation and in-memory structures. Third, we will analyze disk space allocation methods and free-space management. Finally, we will discuss performance optimization and crash recovery mechanisms.

## Slide 3: File Concept & Management (0:50 – 1:40 | ~50 sec)

To the user, a file is a contiguous logical address space defined by attributes stored in a directory, such as its name, size, and location. However, when multiple processes access the same file concurrently, the OS tracks state using a two-level open-file table. As shown on the right, Process A and Process B each maintain their own per-process file pointer—at 10 KB and 50 KB respectively. Both entries point to a single system-wide open-file table entry, which tracks the global open count of 2 and enforces concurrent access control using shared or exclusive locks.

## Slide 4: Directory & Mounting (1:40 – 2:30 | ~50 sec)

Directories organize files efficiently and have evolved across three primary structures. Tree-structured directories allow hierarchical grouping and path names. Acyclic-graph directories enable file sharing via links, relying on reference counts to safely delete shared files. General graphs allow arbitrary links, which require cycle detection and garbage collection to prevent infinite loops. Additionally, before any external storage volume can be accessed, it must be mounted onto an empty directory known as a mount point, where the OS verifies the file system format and updates its in-memory mount table.

## Slide 5: Protection & Access Control (2:30 – 3:20 | ~50 sec)

Multi-user systems must regulate operations like reading, writing, and executing. UNIX implements a compact permission model using three user classes: Owner, Group, and Public. Looking at our example on the right, the octal value 761 maps to binary bit masks: 111 gives the Owner full read, write, and execute permissions; 110 grants the Group read and write access; and 001 restricts the Public to execute-only. In contrast, Windows uses Access-Control Lists (ACLs), which offer much finer granularity by specifying explicit Allow or Deny rules for individual users and groups.

## Slide 6: Layered File System (3:20 – 4:10 | ~50 sec)

To manage complexity, file systems are designed in modular layers. At the top, the Logical File System manages metadata via File Control Blocks, or inodes, and translates file names. Next, the File-Organization Module maps logical file blocks to physical disk block numbers. Beneath that, the Basic File System issues generic block read and write commands while managing memory buffers and caches. Finally, I/O Control device drivers translate these commands into hardware-specific signals like sectors and tracks. While layering reduces code duplication, it introduces slight execution overhead per I/O operation.

## Slide 7: In-Memory Structures: open() vs. read() (4:10 – 5:00 | ~50 sec)

This diagram illustrates why separating open() from read() is critical for performance. When an application calls open("data.txt"), the OS searches the directory structure on secondary storage and caches the file's FCB—or inode—inside the system-wide open-file table in kernel memory. It then returns a file descriptor to the process. Once the file is open, subsequent read(index) calls completely bypass directory lookups. The kernel simply uses the per-process file pointer and the cached FCB in memory to locate and fetch the target data blocks directly.

## Trans

Now, how are those data blocks actually organized and managed on the physical disk? I will hand it over to my partner, **lechan** to walk you through disk space allocation and recovery.

---

## Slide 8: Allocation Methods — Contiguous vs. Linked (5:00 – 5:55 | ~55 sec)

Next, how does the OS allocate physical blocks on disk? In Contiguous Allocation, shown at the top right, File A occupies consecutive blocks 0, 1, and 2. While this provides maximum sequential and random access speed, it suffers from external fragmentation and makes growing files difficult. Linked Allocation solves fragmentation by scattering blocks anywhere on disk, such as File B spanning blocks 1, 4, and 5, terminated by a nil pointer (-1). However, following pointers across the disk makes random access slow. File Allocation Table (FAT) systems optimize this by caching all block pointers in a single memory table for fast lookups.

## Slide 9: Allocation Methods — Indexed & UNIX Inode (5:55 – 6:50 | ~55 sec)

Indexed Allocation supports fast random access without external fragmentation by grouping all block pointers into a per-file index block, though dedicating a full index block wastes space for tiny files. To balance speed and capacity, UNIX uses a combined Inode scheme. As shown on the right, an inode stores file metadata alongside 12 Direct Block pointers, giving small files instant, single-step access to data. For larger files, the inode dynamically scales up using Single, Double, and Triple Indirect pointers, which traverse multiple levels of index blocks to support massive file sizes.

## Slide 10: Free-Space Management (6:50 – 7:30 | ~40 sec)

To track unallocated disk space, the OS commonly uses a Bit Vector, or Bit Map, where each bit represents a block. In our example 00111001, 1 indicates free blocks—2, 3, 4, and 7—allowing CPUs to rapidly locate contiguous space using bit-level instructions. Alternatively, a Linked Free-Space List chains all free blocks together via pointers ending at nil, which requires no extra metadata space but is slower to traverse. To optimize linked lists, Grouping stores multiple free block addresses inside the first free block, while Counting tracks a starting address alongside the count of contiguous free blocks.

## Slide 11: Performance & Recovery (7:30 – 8:05 | ~35 sec)

Finally, modern file systems optimize runtime speed and crash resilience. For performance, a Unified Buffer Cache merges the virtual memory page cache and the file system buffer cache into a single memory pool, eliminating double caching and saving RAM. For reliability, Journaling—or Write-Ahead Logging—sequentially records metadata updates to a journal before committing changes to disk. If the system crashes, recovery simply replays the uncommitted journal entries in seconds, completely avoiding slow, full-disk consistency scans like fsck.

## Slide 12: Ending (8:05 – 8:15 | ~10 sec)

That concludes our presentation on Operating System File Systems. Thank you very much for your listening, and we welcome any questions.

---

2026 1201
