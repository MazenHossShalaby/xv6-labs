#include "types.h"
#include "param.h"
#include "memlayout.h"
#include "riscv.h"
#include "spinlock.h"
#include "proc.h"
#include "defs.h"
#include "lab.h"

int
usyscall_alloc(struct proc *p)
{
  p->usyscall = (struct usyscall *)kalloc();
  if(p->usyscall == 0)
    return -1;

  memset(p->usyscall, 0, PGSIZE);
  p->usyscall->pid = p->pid;
  return 0;
}

void
usyscall_free(struct proc *p)
{
  if(p->usyscall)
    kfree((void*)p->usyscall);
  p->usyscall = 0;
}

int
usyscall_map(pagetable_t pagetable, struct proc *p)
{
  if(mappages(pagetable, USYSCALL, PGSIZE,
              (uint64)(p->usyscall), PTE_R | PTE_U) < 0)
    return -1;

  return 0;
}

void
usyscall_unmap(pagetable_t pagetable)
{
  uvmunmap(pagetable, USYSCALL, 1, 0);
}