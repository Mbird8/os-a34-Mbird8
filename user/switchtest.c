#include "kernel/types.h"
#include "user/user.h"

struct context { uint64 ra, sp, s[12]; };
void thread_switch(struct context *, struct context *);

static struct context mainctx, otherctx;
static char stack[8192] __attribute__((aligned(16)));

static void
other(void)
{
  printf("in other\n");
  thread_switch(&otherctx, &mainctx);
  printf("back in other\n");
  thread_switch(&otherctx, &mainctx);
}

int
main(void)
{
  otherctx.ra = (uint64)other;                    // where to start
  otherctx.sp = (uint64)(stack + sizeof(stack));  // stacks grow down
  thread_switch(&mainctx, &otherctx);
  printf("back in main\n");
  thread_switch(&mainctx, &otherctx);
  printf("done\n");
  exit(0);
}