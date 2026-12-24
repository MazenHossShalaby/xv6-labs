#include "types.h"
#include "param.h"
#include "memlayout.h"
#include "riscv.h"
#include "defs.h"
#include "lab.h"

void
vmprint_walk(pagetable_t pagetable, int level, uint64 va)
{
  for(int i = 0; i < 512; i++){
    pte_t pte = pagetable[i];
    if((pte & PTE_V) == 0)
      continue;

    uint64 entry_va = va | ((uint64)i << PXSHIFT(level));
    uint64 pa = PTE2PA(pte);

    for(int d = 0; d < 3 - level; d++)
      printf(" ..");
    printf("%p: pte %p pa %p\n", (void *)entry_va, (void *)pte, (void *)pa);

    if(!PTE_LEAF(pte) && level > 0)
      vmprint_walk((pagetable_t)pa, level - 1, entry_va);
  }
}
