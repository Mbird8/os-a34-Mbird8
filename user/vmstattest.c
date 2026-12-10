#include "kernel/types.h"
#include "kernel/vmstat.h"
#include "user/user.h"

void
show(char *when)
{
  struct vmstat st;
  if(vmstat(&st) < 0){
    printf("vmstat failed\n");
    exit(1);
  }
  printf("%s: sz=%lu resident=%lu lazy=%lu ptpages=%lu free=%lu\n",
         when, st.sz, st.resident, st.lazy, st.ptpages, st.freepages);
}

int
main(void)
{
  show("start");
  char *p = sbrklazy(10*4096);
  show("after sbrklazy");
  p[0] = 1;
  show("after touch");
  exit(0);
}