#include "kernel/types.h"
#include "user/user.h"

#define NTHREAD 8
#define STACKSZ 8192

struct context { uint64 ra, sp, s[12]; };
enum { FREE, RUNNABLE, EXITED };

struct thread {
  int state;
  int gen;                 // bumped each time the slot is freed
  struct context ctx;
  void (*fn)(void *);
  void *arg;
};

static struct thread threads[NTHREAD];
static char stacks[NTHREAD-1][STACKSZ] __attribute__((aligned(16)));
static int cur;

void thread_switch(struct context *, struct context *);
void thread_exit(void) __attribute__((noreturn));

void
thread_init(void)
{
  threads[0].state = RUNNABLE;
  cur = 0;
}

int
thread_self(void)
{
  return cur;
}

void
thread_yield(void)
{
  for(int k = 1; k < NTHREAD; k++){
    int next = (cur + k) % NTHREAD;
    if(threads[next].state == RUNNABLE){
      int old = cur;
      cur = next;
      thread_switch(&threads[old].ctx, &threads[next].ctx);
      return;
    }
  }
}

// every new thread begins here
static void
thread_start(void)
{
  threads[cur].fn(threads[cur].arg);
  thread_exit();
}

int
thread_create(void (*fn)(void *), void *arg)
{
  for(int i = 1; i < NTHREAD; i++){
    struct thread *t = &threads[i];
    if(t->state != FREE)
      continue;
    memset(&t->ctx, 0, sizeof(t->ctx));
    t->ctx.ra = (uint64)thread_start;
    t->ctx.sp = (uint64)(stacks[i-1] + STACKSZ);
    t->fn = fn;
    t->arg = arg;
    t->state = RUNNABLE;
    return i;
  }
  return -1;
}

void
thread_exit(void)
{
  threads[cur].state = EXITED;
  thread_yield();
  exit(0);   // reached only if no thread can run
}

int
thread_join(int tid)
{
  if(tid < 0 || tid >= NTHREAD || tid == cur || threads[tid].state == FREE)
    return -1;
  int gen = threads[tid].gen;
  while(threads[tid].gen == gen && threads[tid].state != EXITED)
    thread_yield();
  if(threads[tid].gen == gen){   // another joiner may have freed it
    threads[tid].state = FREE;
    threads[tid].gen++;
  }
  return 0;
}

struct mutex { int locked; };

void
mutex_lock(struct mutex *m)
{
  while(__sync_lock_test_and_set(&m->locked, 1) != 0)
    thread_yield();
}

void
mutex_unlock(struct mutex *m)
{
  __sync_lock_release(&m->locked);
}