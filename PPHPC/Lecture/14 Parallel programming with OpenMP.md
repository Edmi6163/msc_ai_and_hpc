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
Where pragmas are preprocessor directives enabling behaviours that are not part of the language.
Most OpenMP constructs apply to the structured block following the directive

The `-fopenmp` compiler flag enables OpenMP support
The environment variable `OMP_NUM_THREADS` can be used to set the default number of threads in the teams that will be created for the parallel regions

A structured block can be a single function call. 
The `-fopenmmp` compiler flag defines the preprocessor variable `_OPENMP`. The clause `num_threads`. 
The `if` clause is evaluated and if its expression evaluates to true, the parallel construct is enabled with `num_threads` thread, otherwise is isgnored. 
To measure the time, OpenMP provides a library routine `omp_get_wtime()` which returns wall clock time in seconds

### Parallel directive
`#pragma omp parallel [clause list]`. When a thread reaches a `parallel` directive, it creates a pool of threads and becomes the master. At the end of the parallel regiorn there is an implicit barrier.
There are commonly used clauses: (slide for lists, too long to write)


## OpenMP worksharing directives
A worksharig directive specifies that the created threads should execute statements, blocks,loop iterations, and tasks cooperatively
There are 4 worksharing directives: 
- for 
- sections 
- single 
- workshare

### Example using parallel and for


# Nested parallelism 
Nested parallelism enabled using the `OMP_NESTED` environmnet variable. Is not enabled by default. E.g => `OMP_NESTED=true ./myprog`
- `omp_get_thread_num()` returns the size size of hte innermost pool to which the calling thread is part of, but if no threadpool is active it returns 1. 
- `omp_get_thread_num()` returns the ID of the calling thread in the innermost pool is part of


`reduction` clause for the parallel directive: `#pragma omp parallel reduction (op: variable list` it specifies the binary associative operator to use to combine local copies of a variable in different threads into a single copy at the master when threads exit
>Reduction operators: +,`*`,-,|,^,&&,||,min,max

One private copy of each variable in the variable list is created for each thread.

## Example estimation of $\pi$
Mathematically we know that $$\int_{0}^{1} \frac{4.0}{(1+x^2)}dx=\pi$$ is it possiible with openmp: 
```c++
#pragma omp parallel for private(x) reduction(+sum)
for(uint64_t k=0;k<num_steps;++k){
x = (k+0.5) * step
sum += 4.0/(1.0 + x*x);
}
p1 = step * sum;
```
x must be private
sum (i.e the reduction variable) is automatically privatized
#todo: Try to implement the estimation of $\pi$ without using the reduction clause


# Mapping iterations to threads
`#pragma omp parallel for schedule(scheduling_class[,chunksize])`
The *schedule* clause of the  **for** directive enables different loop iterations distribution policies (iterations scheduling). For classes: 
- static work assigned to threads statically at compile time in a cyclic fashion, if chunksize is not set then $\frac{n iterations}{nthreads}$ 
- the default schedule is implementation dependent, in GCC is **static**

Recall -> When creating the threads there is overhead

### static schedule examples

# Dynamic schedule
For the dynamic schedile and guided schedule clauses the iterations are split into chunks of chunksize consecutive iterations
The dynamic schedule requires more work at runtime (thus more overhead that the static schedule), but it guarantees better workload balancing among Workers in the presence of unpredictable or highly variable work per iteration -> the chunksize is another critical factor, the optimal value is system - and application-dependent

### Example: All-pairs distance Matrix
Results obtained running the `all_pair.cpp` implementation for the MNIST dataset on the cluster front-end node

## The collaps clause
Specifies how many loops in a loop nest be collapsed into one large iteration space and then divided according to the schedule clause

### Worksharing sections directive
```
#pragma omp sections [clause list]
```
The sections directive enables specification of task parallelism

## OpenMP synch constructs


# OpenMP tasks (from 3.0)
Not all programs have easily parallelizable loops (even if loops are the main sources of parallelism) -> think about `while` loop. Like Divide and Conquer algorithm (quicksort,merge-sort algorithms) adn data streaming computations (producer-consumer pattern).
- Creating tasks with the **task** directive is more flexible than **sections**

>Sections are defined statically, while tasks can be dynamically created


In OpenMP, a task is an independent unit of work created inside a parallel region that can run immediately or later, possibly by a different thread -> deferred tasks live in a task pool managed by the OpenMP runtime. Task scheduling happens at shceduling points, runtime scheduling decisions can be influenced by dependencies and priorities

An OpenMP task is composed of: 
- The code to execute 
- its data environmnent, including shared and private variables 
- Task related control information managed by runtime


Task life-cycle: created -> running -> completed 
					-> deferred   // Look slide for flow charts


## Task scheduling points, overview 
Task scheduling points are points in the program where the OpenMP runtime can schedule tasks for execution

There are 2 types of task: 
- Implicit: 
	- Created automatically at the start of a parallel region, one per thread
	- The initial task exists before any parallel region on the primary thread
	- At barriers (explicit or implicit), each implicit task waits for its child tasks
- Explicit
	- Created explicitly by the `#pragma omp task` inside a running task. If many threads reach the code containing the directive, many tasks are created

### OpenMP task directive
`#pragma omp task [clause list]`

## Example
```c++
```

# Data scoping for tasks
Data scoping for tasks is tricky if the scope is not exmplicitly specified.
I no default clause is specified, then: 
- static and global variables are shared
- local variables are private
- variables for orphaned tasks are `firstprivate`

The threads **barrier** waits for all threads to arrive, and each thread also waits for the completion of its own child tasks. 

## Final vs if clauses
It is possible to control the generation of tasks. 

The **final** and **if** clauses are similar but with different effects
- **if(cond)**: if cond evaluate to false, the region is executed immediatly by the current thread -> no deferred task is created


# Task generation
The typical pattern for task generation is: 
```c++
#pragma omp parallel {
	....
	#pragma omp single 
	{ 
		for(int i =0;i<NTASKS;++i)
			#pragma omp taks 
			{
				processTask(...);
			}
	}//single 
}//parallel
```

#### Taskloop
The **taskloop** construct is designed for parallelizing loops using tasks
- Automatically generates tasks from loop iterations, enabling dynamic scheduling `#praggma omp taskloop [clause list]`
Decompose a loop into chunks and create one task for each chunk.
