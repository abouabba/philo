# Philosophers

A concurrent programming project from the 1337 / 42 Network curriculum, inspired by the dining philosophers problem. The aim is to coordinate multiple workers sharing limited resources while avoiding concurrency errors.

## Project structure

| Directory | Purpose |
| --- | --- |
| [philo](philo/) | Mandatory implementation. |
| [philo_bonus](philo_bonus/) | Bonus implementation. |

## Usage

```bash
git clone https://github.com/abouabba/philo.git
cd philo/philo
make
./philo 5 800 200 200
```

The standard project interface takes the number of philosophers, time to die, time to eat, time to sleep, and an optional minimum number of meals. Times are expressed in milliseconds. Use the bonus directory's own build instructions for the bonus executable.

## Learning objectives

- Concurrent execution and synchronization
- Shared-resource coordination and race-condition prevention
- Accurate timing and lifecycle management
- Preventing unsynchronized access to shared state
- Debugging and testing edge cases

## Author

[Abdessamad Bouabbadi](https://github.com/abouabba) — 1337 / 42 Network.
