# Philosophers

*42 School project — jaimega2*

## About

Implementation of the **Dining Philosophers Problem** using POSIX threads and mutexes. N philosophers sit at a round table with N forks (one between each pair). Each philosopher needs two forks to eat. The challenge: prevent deadlock, avoid race conditions, and ensure no philosopher starves.

## Usage

```bash
make
./philo number_of_philosophers time_to_die time_to_eat time_to_sleep [number_of_times_each_philosopher_must_eat]
```

| Argument | Description |
|---|---|
| `number_of_philosophers` | Number of philosophers and forks (1–200) |
| `time_to_die` (ms) | Time before a philosopher dies without eating |
| `time_to_eat` (ms) | Time it takes to eat |
| `time_to_sleep` (ms) | Time spent sleeping |
| `[must_eat]` | Optional — stop when all philosophers eat this many times |

```bash
# 5 philosophers, won't die
./philo 5 800 200 200

# Stop after each philosopher eats 7 times
./philo 5 800 200 200 7

# 1 philosopher — dies (no second fork)
./philo 1 800 200 200

# Tight timing test
./philo 4 410 200 200
```

Each action is logged as:
```
[timestamp_ms] [philo_id] [action]
```

## Project Structure

```
philosophers/
├── Makefile
├── includes/
│   └── philo.h          # Structs and prototypes
└── srcs/
    ├── main.c           # Entry point
    ├── parsing.c        # Argument validation
    ├── parse_utils.c    # Parsing helpers
    ├── init.c           # Data initialization
    ├── init_utils.c     # Philosopher init helpers
    ├── simulation.c     # Thread creation and lifecycle
    ├── actions.c        # eat / sleep / think
    ├── utils.c          # Timing and thread-safe printing
    ├── monitor.c        # Death detection thread
    ├── monitor_utils.c  # Monitor helpers
    └── cleanup.c        # Resource deallocation
```

## Key Technical Decisions

### Deadlock Prevention
Even-numbered philosophers pick the right fork first; odd-numbered pick the left first. This breaks the circular wait condition.

### Race Condition Prevention
All shared state is mutex-protected:
- `forks[]` — one mutex per fork
- `write_lock` — prevents interleaved console output
- `death_lock` — protects the `someone_died` flag
- `meal_lock` per philosopher — protects `last_meal_time` and `meals_eaten`

### Death Detection
A dedicated monitor thread polls every **100 microseconds** to detect death within the required 10ms window. `last_meal_time` is updated at the start of eating as per subject specification.

### Timing Precision
Custom `ft_usleep()` uses a busy-wait loop with `usleep(100)` intervals instead of a single `usleep()` call, which is too imprecise for tight timing requirements.

## Concepts Covered

- POSIX threads (`pthread_create`, `pthread_join`)
- Mutex locks (`pthread_mutex_lock/unlock/init/destroy`)
- Deadlock and starvation prevention
- Race condition detection and avoidance
- Precise time measurement with `gettimeofday()`
