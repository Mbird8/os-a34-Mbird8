#include "kernel/types.h"
#include "user/user.h"

struct mutex { int locked; };
void thread_init(void);
int  thread_create(void (*fn)(void *), void *arg);
void thread_yield(void);
int  thread_join(int tid);
void mutex_lock(struct mutex *m);
void mutex_unlock(struct mutex *m);

static struct mutex lock;
static int count;

static void
worker(void *arg)
{
  for(int i = 0; i < 100; i++){
    mutex_lock(&lock);
    int old = count;
    thread_yield();       // let others try to interfere
    count = old + 1;
    mutex_unlock(&lock);
    thread_yield();
  }
}

int
main(void)
{
  int tid[3];
  thread_init();
  for(int i = 0; i < 3; i++)
    tid[i] = thread_create(worker, 0);
  for(int i = 0; i < 3; i++)
    thread_join(tid[i]);
  printf("count = %d (expected 300)\n", count);
  exit(0);
}