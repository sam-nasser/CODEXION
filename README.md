
*This project has been created as part of the 42 curriculum by sanasser.*

# Codexion

## Description

Codexion is a multithreaded simulation written in C, inspired by
the Dining Philosophers problem.

The project simulates multiple coders competing for shared USB
dongles. Each coder requires two dongles to compile before
continuing to debug and refactor their code.

The main objective is to understand concurrency, thread
synchronization, resource management and scheduling algorithms.

### Technical concepts

- POSIX threads (pthread)
- Mutexes and condition variables
- Concurrent programming
- Race conditions
- Deadlock prevention
- Starvation prevention
- Priority queues and heaps
- Resource management
- FIFO and EDF scheduling

## Instructions

### Compilation

```bash
make
```

### Execution

```bash
./codexion number_of_coders time_to_burnout time_to_compile \
time_to_debug time_to_refactor number_of_compiles_required \
dongle_cooldown scheduler
```

### Arguments

| Argument | Description |
|---|---|
| number_of_coders | Number of concurrent coders |
| time_to_burnout | Maximum time before burnout |
| time_to_compile | Compilation duration |
| time_to_debug | Debugging duration |
| time_to_refactor | Refactoring duration |
| number_of_compiles_required | Required compilations per coder |
| dongle_cooldown | Waiting time before reusing a dongle |
| scheduler | Scheduling policy: fifo or edf |

All time values are expressed in milliseconds.

### Examples

FIFO scheduling:

```bash
./codexion 5 1000 200 200 100 5 50 fifo
```

EDF scheduling:

```bash
./codexion 5 1000 200 200 100 5 50 edf
```

### Makefile rules

- `make`: Compile the project.
- `make clean`: Remove object files.
- `make fclean`: Remove object files and executable.
- `make re`: Recompile the project.

## Scheduling Algorithms

### FIFO (First In, First Out)

Coders receive access to shared resources according to the
arrival order of their requests.

### EDF (Earliest Deadline First)

Priority is given to the coder with the earliest burnout
deadline.

The deadline is calculated as:

deadline = last_compile_start + time_to_burnout

A heap-based priority queue manages resource requests
according to the selected scheduling policy.

## Blocking cases handled

### Deadlock prevention

A deadlock occurs when multiple threads wait indefinitely
for resources held by each other.

The four Coffman conditions are:

1. Mutual exclusion
2. Hold and wait
3. No preemption
4. Circular wait

Deadlock prevention requires breaking at least one of
these conditions through coordinated resource acquisition.

### Starvation prevention

FIFO and EDF scheduling regulate access to shared dongles
to reduce the risk of coders waiting indefinitely.

### Race conditions

Shared resources and variables are protected using mutexes
to prevent unsynchronized concurrent access.

### Dongle cooldown

After a dongle is released, it cannot be acquired again
until its cooldown period has elapsed.

### Burnout detection

A dedicated monitor thread checks coder deadlines and
terminates the simulation when a coder burns out.

The burnout notification must be printed within 10 ms
of the actual burnout deadline.

### Log serialization

A dedicated mutex protects terminal output, preventing
multiple threads from printing overlapping messages.

## Thread synchronization mechanisms

### POSIX threads

Each coder is represented by an independent thread created
using pthread_create().

Threads are joined using pthread_join() before the program
releases its resources.

### Mutexes

Mutexes protect shared resources, including:

- Dongle ownership
- Compilation counters
- Coder timestamps
- Simulation state
- Terminal output

### Condition variables

Condition variables allow threads to wait for resource
availability or changes in shared state without continuously
polling resources.

### Monitor thread

The monitor supervises coder deadlines and compilation
counters.

Access to shared simulation state must be synchronized
between the monitor and coder threads.

The simulation terminates when a coder burns out or when
all coders complete the required number of compilations.

## Resources

- POSIX Threads:
  https://man7.org/linux/man-pages/man7/pthreads.7.html

- Mutexes:
  https://man7.org/linux/man-pages/man3/pthread_mutex_lock.3p.html

- Condition variables:
  https://man7.org/linux/man-pages/man3/pthread_cond_wait.3p.html

- Dining Philosophers Problem:
  https://en.wikipedia.org/wiki/Dining_philosophers_problem

- Earliest Deadline First:
  https://en.wikipedia.org/wiki/Earliest_deadline_first_scheduling

- Linux manual pages:
  https://man7.org/linux/man-pages/

[Complete this section with the specific source files,
functions and implementation tasks where AI was used.]
