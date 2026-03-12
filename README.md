_This project has been created as part of the 42 curriculum by scostant._

# Philo — Dining Philosophers (42 school project)

## Description

This project simulates the classic Dining Philosophers problem using C and POSIX threads. The goal is to manage synchronization and timing so that philosophers can eat, think, and sleep without causing deadlocks or starvation. The project demonstrates correct use of mutexes, thread management, and precise event timing.

## Instructions

### Build

Requirements: gcc or clang, make.

From the project root run:

    make

This produces the executable `./philo`.

To rebuild from scratch:

    make fclean && make

### Usage

    ./philo number_of_philosophers time_to_die time_to_eat time_to_sleep [number_of_times_each_philosopher_must_eat]

Arguments

- `number_of_philosophers` — integer > 0
- `time_to_die` — milliseconds; philosopher dies if they do not start eating within this time
- `time_to_eat` — milliseconds spent eating
- `time_to_sleep` — milliseconds spent sleeping
- `number_of_times_each_philosopher_must_eat` — (optional) stop the simulation when each philosopher has eaten this many times

Validation rules

- All arguments must be positive integers that fit in a signed 32-bit int.
- Inputs that are non-integer, negative, zero (where not allowed), or exceed 2,147,483,647 should be rejected and reported as invalid.

Output

The program prints timestamped events in the format:

    <timestamp_in_ms> <philosopher_id> <action>

Actions include:
- `has taken a fork`
- `is eating`
- `is sleeping`
- `is thinking`
- `died`

Once a `died` event is printed, the simulation stops.

## Examples and expected behaviour

- `./philo 1 200 200 200`
  - Philosopher 1 takes a fork and dies after ~200 ms.
- `./philo 2 800 200 200`
  - No philosopher dies.
- `./philo 5 800 200 200`
  - No philosopher dies.
- `./philo 5 800 200 200 7`
  - Program stops when each philosopher has eaten 7 times.
- `./philo 4 410 200 200`
  - No philosopher dies.
- `./philo 4 310 200 200`
  - A philosopher dies.

Invalid input examples (program should print an error and exit):

- `./philo 4 500 200 1.2`  (non-integer)
- `./philo 4 -500 200 200` (negative value)
- `./philo 4 500 200 214748364732` (overflow / out of int32 range)

Timing-sensitive example:

- `./philo 4 200 210 200`
  - A philosopher should die; the death must be printed before 210 ms in correct implementations.

## Notes

- The project is timing- and concurrency-sensitive — small timing differences can change outcomes.
- Ensure mutexes/locks are used to avoid race conditions when printing and updating shared state.
- The program must stop cleanly (join threads, free resources) on completion or on a death event.

## Repository structure (important files)

- `philo.c`, `routine.c`, `monitor.c`, `init.c`, `parse_arguments.c`, `utils.c`, `eating_helpers.c`, `actions.c`, `cleanup.c` — core C source files
- `philo.h` — project header
- `Makefile` — build rules

## Resources

- [Dining Philosophers Problem — Wikipedia](https://en.wikipedia.org/wiki/Dining_philosophers_problem)
- [POSIX Threads Programming](https://computing.llnl.gov/tutorials/pthreads/)
- [Mutex (Wikipedia)](https://en.wikipedia.org/wiki/Mutual_exclusion)
- [42 Subject PDF] (if available from your intranet)

**AI usage:**
AI (GitHub Copilot) was used for code review, header and README formatting, and for suggestions on project structure and documentation. All code was written and validated by the author.

## License

No license specified. Use this repository as a learning reference only.
