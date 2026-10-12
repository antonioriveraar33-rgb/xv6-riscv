#define NPROC       64                // maximum number of processes
#define NCPU        8                 // maximum number of CPUs
#define NOFILE      16                // open files per process
#define NFILE       100               // open files per system
#define NINODE      50                // maximum number of active i-nodes
#define NDEV        10                // maximum major device number
#define ROOTDEV     1                 // device number of file system root disk
#define MAXARG      32                // max exec arguments
#define MAXOPBLOCKS 10                // max # of blocks any FS op writes
#define LOGBLOCKS   (MAXOPBLOCKS * 3) // max data blocks in on-disk log
#define NBUF        (MAXOPBLOCKS * 3) // size of disk block cache
#define FSSIZE      2000              // size of file system in blocks
#define MAXPATH     128               // maximum file path name
#define USERSTACK   1                 // user stack pages
// PA2: Available scheduling policies.
#define SCHED_RR       0
#define SCHED_PRIORITY 1
// Select the scheduling policy at compile time.
#define SCHED_POLICY SCHED_PRIORITY
// Priority limits.
#define MAXPRIORITY    49
#define MAXEFFPRIORITY 99
// PA2 Task 5: Enable or disable priority aging.
#define ENABLE_AGING 1
