// Functions shared between the lab files.

// Part 1: part1_usyscall.c
int             usyscall_alloc(struct proc *);
void            usyscall_free(struct proc *);
int             usyscall_map(pagetable_t, struct proc *);
void            usyscall_unmap(pagetable_t);

// Part 2: part2_vmprint.c
void            vmprint_walk(pagetable_t, int, uint64);
