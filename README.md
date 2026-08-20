*This project has been created as part of the 42 curriculum by <login1>[, <login2>[, <login3>[...]]].*

# Codexion

## Description

Codexion is a pthread simulation of coders sharing circular, cooldown-bound
dongles. A coder must atomically reserve its two neighbouring dongles before
compiling, then releases them before debugging and refactoring.

## Instructions

```sh
make
./codexion number_of_coders time_to_burnout time_to_compile time_to_debug time_to_refactor number_of_compiles_required dongle_cooldown scheduler
```

All times are positive milliseconds, except cooldown which may be zero.
`scheduler` is either `fifo` or `edf`.

## Scheduler and architecture

Each coder has one thread; the program also starts a manager and a monitor
thread. Requests live in an in-repository custom priority container. FIFO
uses arrival time and a monotonically increasing sequence; EDF uses deadline,
then arrival, sequence, and ID. The manager selects the highest-priority
eligible request, atomically reserves both dongles, and wakes that coder.

## Blocking cases handled

Circular wait is removed: coders never take one dongle while waiting for the
other. The manager reserves both or neither, locking dongles in increasing ID
order. A single coder has only one distinct dongle and therefore safely burns
out. Cooldown is checked before every grant. The monitor checks compile-start
deadlines at a one-millisecond cadence and serializes the burnout transition
with grants and compile starts using the state mutex. FIFO/EDF ordering is
deterministic; independent eligible pairs may run concurrently.

## Thread synchronization mechanisms

`state_lock` protects stop state, coder state, requests, and deadline/count
updates. Each dongle has its own mutex and is reserved/released as an ordered
pair. `state_cond` wakes the manager and resource waiters; `print_lock`
serializes complete logs. All threads observe stop and are joined before data,
conditions, or mutexes are destroyed.

## Testing

Try completion, burnout, one-coder, cooldown, and both scheduler modes:

```sh
./codexion 2 1000 100 100 100 2 0 fifo
./codexion 5 2000 100 100 100 3 20 edf
./codexion 1 100 10 10 10 1 0 fifo
```

## Resources

- `man pthread_create`, `man pthread_mutex_lock`, and `man pthread_cond_wait`
- POSIX pthread and `clock_gettime(3)` documentation
- *The Little Book of Semaphores*, Allen B. Downey
- AI usage: OpenAI Codex assisted with the implementation and documentation;
  the repository was inspected, compiled, and exercised locally afterward.
