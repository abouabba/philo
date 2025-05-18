# ifndef PHILO_H
#define PHILO_H

#include <stdlib.h>
#include <unistd.h>
#include <pthread.h>    // pthreads and mutexes
#include <sys/time.h>   // gettimeofday
#include <stdio.h>


// philo/
// ├── Makefile
// ├── philo.c            main logic
// ├── philo.h            headers & structs
// ├── init.c             initialize data
// ├── routine.c          philosopher life cycle
// ├── utils.c            helper functions (time, printing, etc)

typedef struct s_philosopher {
    int             id;
    int             meals_eaten;
    long long       last_meal_time;
    pthread_t       thread;
    pthread_mutex_t *left_fork;
    pthread_mutex_t *right_fork;
    struct s_rules  *rules;
}               t_philosopher;

typedef struct s_rules {
    int             nb_philos;
    int             time_to_die;
    int             time_to_eat;
    int             time_to_sleep;
    int             nb_meals;
    long long       start_time;
    int             someone_died;
    pthread_mutex_t *forks;
    pthread_mutex_t write_lock;
    t_philosopher   *philos;
}               t_rules;

// Utils
int	ft_isdigit(int c);
int	ft_atoi(const char *str);
int is_valid_number(char *str);

// Time and Printing
long long get_time(void);
void print_action(t_philosopher *philo, char *action);

// Initialization
int parse_args(int ac, char **av, t_rules *rules);
int allocate_resources(t_rules *rules);
int init_mutexes(t_rules *rules);
void init_philosophers(t_rules *rules);
int init_all(int ac, char **av, t_rules *rules);

// Philosopher Routine
void *philosopher_routine(void *arg);

// Monitoring and Cleanup
void monitor_philosophers(t_rules *rules);
void cleanup(t_rules *rules);

# endif