*This project has been created as part of the 42 curriculum by nda-roch.*

# codexion

## Description
Codexion is a concurrency project about coders sharing USB dongles. Every coder is a thread. To compile, a coder needs the dongle on its left and the dongle on its right. After compiling, the coder debugs, then refactors, then tries to compile again. If a coder goes too long without starting a compile, it burns out and the simulation stops.

The idea comes from the Dining Philosophers problem by Dijkstra, and from the 42 Philosophers project, which is built on it. In that setup, philosophers sit at a round table with one fork between each pair, and they need two forks to eat. Codexion swaps the philosophers for coders and the forks for USB dongles.

The goal is to keep everyone alive without deadlocks, data races or mixed up logs. Dongles are handed out with either FIFO or EDF (earliest deadline first), and each dongle has a cooldown after it is released.

## Instructions
Build it with make. The object files go in obj/.

- `make` builds `codexion`
- `make clean` removes the object files
- `make fclean` also removes `codexion`
- `make re` does fclean and then make

Run it like this:

```
./codexion number_of_coders time_to_burnout time_to_compile time_to_debug time_to_refactor number_of_compiles_required dongle_cooldown scheduler
```

All times are in milliseconds. The scheduler is `fifo` or `edf`. All eight arguments are required.

Bad input is rejected with an error message and exit code 1. That covers negative numbers, non-integers, values that are too big, and a scheduler that isn't fifo or edf. Zero is allowed for every numeric field. With zero coders the sim prints nothing and exits. A zero `number_of_compiles_required` stops the sim right away, and a zero `time_to_burnout` makes every coder burn out at once.

Some examples:

```
./codexion 1 800 200 200 200 10 0 fifo
./codexion 5 2000 200 200 200 10 0 fifo
./codexion 5 2000 200 200 200 7 0 edf
```

The first one burns out at about 800 ms, since one coder can't get two dongles. The other two run until every coder has compiled enough times, with no burnout.

To check for races, run it under Helgrind or ThreadSanitizer, for example `valgrind --tool=helgrind ./codexion 5 2000 200 200 200 10 0 fifo`.

## Status
All the mandatory parts work. Both schedulers run, burnout is detected, and the logs stay in order. Helgrind and ThreadSanitizer report no errors on the test runs I did. Norminette passes on every file.


## Blocking cases handled

**Deadlock.** A deadlock needs all four Coffman conditions: mutual exclusion, hold and wait, no preemption, and circular wait. Mutual exclusion is the point of a dongle, and a coder does hold one dongle while it waits for the other, so those two stay. Nothing can take a dongle away from a coder, so no preemption either. The fix is in the order of the takes. Coders with an even id take their left dongle first, and coders with an odd id take their right dongle first. The first picks collide on the same dongles, so a full circle where everyone holds one dongle can't form. If the second take fails, for example because the sim stopped, the first dongle is released before returning.

**Starvation.** Each dongle has its own heap of waiting coders. FIFO sorts by arrival number, and EDF sorts by last compile start plus time to burnout, so the coder closest to burning out is on top. Only the coder on top of the heap takes the dongle, so the others keep waiting in line.

**Cooldown.** When a dongle is released, its `time_to_free` is set to the release time plus the cooldown. A coder waiting on a cooling dongle uses a timed wait until that moment, so it wakes up without anyone having to signal it.

**Precise burnout.** The monitor thread checks every coder about every millisecond. When one is burned out, the monitor stops the sim first (sim_running and is_sim_stop are set, and the waiting coders are woken up) and only then prints the burned out line. This way no coder prints a new state after the burnout line.

**Log serialization.** Every print goes through `log_mutex`. The timestamp is also taken while the lock is held, so the lines come out in time order and never mix on one line.

**Clean stop.** A coder that is waiting for a dongle when the sim stops wakes up, sees is_sim_stop, removes itself from the heap and returns without taking anything.

## Thread synchronization mechanisms

- **`pthread_mutex_t` per dongle (`dongle->mutex`).** Protects `is_held`, `time_to_free`, the heap, the arrival counter and `is_sim_stop`. The check that a dongle is free and the mark that it is taken happen in the same locked section, so two coders can't both take it. For example, `take_dongle` locks, checks `dongle_ready`, sets `is_held` and pops itself from the heap, all before it unlocks.
- **`pthread_cond_t` per dongle (`dongle->coders_waiting`).** Coders sleep on it while the dongle is held or cooling down. It uses CLOCK_MONOTONIC so the timed waits match `get_time`. Each state change is made under the mutex, and the broadcast also runs under the mutex, so a waiter can't miss the change. After waking, every waiter checks its condition again.
- **`state_mutex`.** Protects `sim_running`, `last_compile_start` and `compile_count`. The monitor reads these, and the coders write them. A coder stamps `last_compile_start` under this lock, so the monitor never sees half a value. The lock is released before any sleep, so the monitor isn't held up.
- **`log_mutex`.** Serializes `printf` in `print_log`.
- **Stop flags.** `sim_running` is set to 0 by the monitor, and the coder loops read it under `state_mutex`. `is_sim_stop` is set per dongle under that dongle's mutex, so a coder waiting on it is woken and leaves.

The monitor talks to the coders only through these shared, locked values. It never calls into a coder's own data without a lock, and the coders never wait on the monitor. The main thread joins the monitor after the coders, and only then frees the shared state.

## Resources

- POSIX threads man pages: `pthread_create(3)`, `pthread_mutex_lock(3)`, `pthread_cond_wait(3)`, `pthread_cond_timedwait(3)`
- `clock_gettime(3)` and `usleep(3)`
- Operating Systems: Three Easy Pieces, the concurrency chapters
- Coffman conditions (Wikipedia, "Deadlock")
- Valgrind manual, the Helgrind section
- ThreadSanitizer documentation (clang.llvm.org)

**AI usage.** I used an AI tutor to learn and to review my reasoning. It helped me read the Helgrind and ThreadSanitizer reports and the test output, and it checked my README against the subject. The code is my own.
