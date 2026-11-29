OpenMp is the most abstract and the mainstream way of writing shared memory parallel code.
Is an API, platform independent in C,C++,Fortran. it works with directives (like `#pragma`), where directives are sort of instruction for compiler. OpenMP is not a parallelizing compiler (parallelism is explicit and avoiding data races and obtaining good speedup, is programmer's reponsiblity). It is natively supported by almost all compilers

# OpenMP targest ease of use
OpenMP does not require thtat single-threaded code be changed for threading. If he compiler is not instructed to process OpenMP directives, the program will execute sequentially.

### OpenMp execution model (fork-join)
Higher level than C++/POSIX threads, implicit mapping and load balancing of tasks
The execution starts with a single thread called Master thread.
The master thread creates a team of Worker threads to execute parallel regions where tasks are computed in parallel by Workers, at the end of a parallel 

## OpeMP memory model
It provides a relaxed consistency model that is similar to weak ordering -> it allows the reordering of accesses withing a thread to different variable. Each thread has its temporary view of the memory. 
The flush directive is used to enforce consistency between a thread's temporary view of memory and the primary memory `#pragma omp flush [variable list]` **Use explicit flushes with care since they can evict cached values, subsequent accesses might reload data from memory**.
Flush operations are implied by all synchronization operations in OpenMP

## OpenMP directives
C and C++ compilers use `#pragma omp` prefix.
Most 