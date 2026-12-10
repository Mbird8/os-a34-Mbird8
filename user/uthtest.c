#include "kernel/types.h"
#include "user/user.h"

void thread_init(void);
int  thread_create(void (*fn)(void *), void *arg);
void thread_yield(void);
int  thread_join(int tid);
int  thread_self(void);

static void
worker(void *arg)
{
  char *name = arg;
  for(int i = 0; i < 3; i++){
    printf("thread %d (%s): step %d\n", thread_self(), name, i);
    thread_yield();
  }
}

int
main(void)
{
  thread_init();
  int a = thread_create(worker, "A");
  int b = thread_create(worker, "B");
  thread_join(a);
  thread_join(b);
  printf("join again: %d\n", thread_join(a));

  int n = 0;
  while(thread_create(worker, "x") >= 0)
    n++;
  printf("created %d before full\n", n);
  for(int i = 1; i <= n; i++)
    thread_join(i);
  printf("done\n");
  exit(0);
}