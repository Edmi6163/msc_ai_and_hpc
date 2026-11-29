Shared memmory multiprocessor (SHMM) system: Any memory location can be accessible by any of the processors 
A *single address space* exists, meaning that each memory location is given a unique address within a single range of addresses. Generally shared memory is more convenient although it does require access to shared data to be controlled by the programmer (recall to SO course). Note that shared memory is not a physical memory (kinda see it like a vector), is a virtual space). 
Program = Algorithm + data structure. In order to move from sequential to parallel the structure must be shared. 

## Shared memory multiprocessor using a single bus 
Even if the code is parallel, bus allow to write just in a sequential way

## Alternatives for programming shmm
- Using heavy weight processes (unix system v or posix )
- Using threads (pthreads (posix threads)), threads can be create through a system call (by operating system)
- New programming langauge for parallel programming (like Ada), not a popular things

### Using heavy weight processes
FORK-JOIN construct, when creating a process the process get cloned `fork()` or `exec()` with a new PID and then created. ( #todo Look for a recall for fork and exec). 
Unix System Calls: No join routine, use exit() and wait()

## Difference between Process and Thread
- Process: completely separate program with its own variables,stack,heap, memory allocation, program count, interrupt, file descriptor
- Threads: shares the same memory space and global variables between routines 
Heap is a balanced tree, and there are objects and stuff manually allocated (dynamical allocated) by the programmer (`malloc`, `new`, `free`). In Stack instead goes variables automatically initialized (like functions, variable declaratian) (statically allocated). 
Stack is related to program counter (PC). So in threads stack is separated (one PC for each executing and) and Heap is shared.

# PThreads
Note it's a library
```c++
phtread_create(&thread1,NULL,proc1,&arg) 
pthread_join(thread1,*status)
```
 `&thread1` because it's the value of the thread ID
 `&arg` the argument to pass

### Detached Threads


### Thread-Safe Routines
Thread safe if they can be called from multiple threads simultaneously and always produce correct results. 
> Standard I/O thread safe (prints messages without interleaving the characters)

System routines that return time may not be thread safe
Routines that access shared data may require care to be made thread safe
! Unsafe: random number generation: Requires an internal status

## Access Shared Data
Access shared data needs careful control.
Consider 2 processes each of which is to add one to a shared data item x. Necessary for the contents of the location x to be read, x +1 computed, and the result written bakc to the location
remember: `x=x+1` are 3 instructions: 
Process 1
```asm
read x 
compute x + 1
write to x
```
Process 2
```asm
read x 
compute x + 1
write to x
```

### Conflict in accessing shared variable
The way to avoid it is critical section (mutual exclusion): 
A mechanism for ensuring that only one process accesses a particular resource at a time is to establish sections of code involving the resource. 
- **Locks**: Simplest mechanism for ensuring mutual exclusion of critical sections, (busy waiting is a way).
- Pthread lock routines: Locks are implemented in Pthreads with mutually exclusive lock variables, or "mutex" variables: 
```c++
pthread_mutex_lock(&mutex1)
//critical section 
pthread_mutex_unlock(&mutex1)
```
Only the thread that locks a mutex can unlock it. 

Recall to deadlock. 

# Locks
Implementing a lock requires 2 operations that must be indivisible: 
- Lock = 0 (`pthread_mutex_lock`)
Critical section
- Lock = 1 (`pthread_mutex_unlock`)
Lock are implemented in Pthread with *mutually exclusive lock variables* or **mutex** variables. 
ATTENTION: Only the thread that locks a mutex con unlock it
 
Deadlock can also occur in a circular fashion with several processes having a resource

Pthread offers one routine that can test whether a lock is actually closed without blocking the thread `pthread_mutex_tyrlock()` but it's really delicate, not really suggested to use it.

# Semaphores
A positive integer (including zero) operated upon by two operations: 
>$P$ operation on semaphores $s$ 

Waits until $s$ is greater than zero and then decrements $s$ by one and allows the porcess to continue: $V$ operation on semaphores $s$
>Increments $s$ by one 

# Monitor
Suite of procedures that provides only way to access shared resource. Only one process can use a monitor procedure at any instant (not really needed the unlock part). Could be implemented using a semaphore or lock to protect entry (Java use monitor and is called sync).

# Condition Variables 
Often, a critical section is to be executed if a specific global condition exists; for example, if a certain value of a variable has been reached. With locks, the global variable would need to be examined at frequent intervals ("polled") within a critical section.
Can be overcome by introducing so-called **condition variables**.
Pthread condition variables: Pthreads arrangement for signal and wait.
action():
```c++
action(){
	pthread_mutex_lock(&mutex1);
	while(c <> 0)
		pthread_cond_wait(cond1,mutex1);
}
```

counter(): 
```c++
counter(){
	pthread_mutex_lock(&mutex1);
	c--;
	if(c=0) pthread_cond_signal(cond1);
}
```

#
No one can acquire the mutex  
Parallel code is a cooperation thing, start with cooperation in mind. 


# Dependency Analysis
Need algorithmic way of recognizing dependencies, for a parallelizing compiler -> Bernstein's conditions. 
# OpenMP
Open Multi-Process is a much modern approach to thread programming. It use `#pragma` statements (that are directive (kinda like message) to compiler). The idea behind OpenMP it's to create a sequential code that can be parallelized by directives, it's done by the compiler.
```c++
#pragma omp ...
```

 (furthre information later in lectures)
# Combined Parallel Work-Sharing Constructs
If a parallel directive is followed by a single *for* directive, it can be combinate into: 


# Shared Memory Programming Performance Issues
All modern computer systems have cache memory. 
## Cache coherence protocol
A **protocol**: a ways of doing things shared between (in this case shared between caches)
*Update policy*: copies of data in all caches are updated at the time one copy is altered. 
*Invalidate policy*: When one copy of data is altered, the smae data in any other cache is invalidated (by resetting a valid bit in the cache)

## False sharing
Diffrent parts of block required by different procesors but not same bytes. If one processor wirtes to one part of the block, copies of the complete in other block in other caches must be updated or invalidated thogh the actuald data is not shared

### Solution for false sharing
Compiler to alter the layout of the data stored in the main memory, separating data only altered by one processor into different block.

### Sequential Consistency
Def by Lamport in slides #todo 

Slide 66 => on top processors, bottom memory. 
Sequential consistency is very important because it's used to make a lot of algorithm work

Writing a parallel program for a system which 

### Program order
*Sequential consistency* 

### Compiler Optimization
The order is not necessarily the ame as the order of the corresponding high level statemets 

### High Performance Processors
Moder processors usually reorder machine instructions internally during execution for increased performance

=> example of processor Re-ordering
P1: 
```
new = a * b
data = new
flag = TRUE
```

P2: 
```
.
.
.
while(flag != TRUE){};
data_copy = 
```

### Relaxing read and write orders
Processors may be able to relax the consistency in terms of the order of reads and writes of one processor with respect to those 

Memory barriers #todo finish
EXAMPLE: 
**Alpha processor**: 


# Shared Memory Program Examples
look at `twolock-ms.cpp` code in Exercises folder
Is a FIFO queue. There is one mutex for the head and one mutex for tail. It separate producer and consumer not concurr for the same critical section.
Empty queue: 
- "$\square$ -> null" 
- not "->null"

Excercise: why there isn't any data race ? and how it could be possible to have it ? 
=> `pthread_cond_signal` unlock only one thread 
=> pthread_cond_broadcast unlock all threads waiting for the condition


---
`pthread_grain.c`:
## Paradigms
- control parallelism 
- data parallelism 
	- map: map $[a_{0},a_{1},\dots] = [f(a_{0},f(a_{1},\dots))]$   
	- reduce: reduce $+[a_{0},a_{1},\dots]= a_{0}+a_{1}+a_{2}+\dots$
	- stencil: $f[a_{0},a_{1},]$ etc etc (usually used in graphics, but also for partial derivate)
GPU: is a cpu that can do this 3 function

Note that `long` type change bit dimension between machine and os. (not really portable), better to use size_t (ask to Cline to change it #todo)
Sum is the only critical section
Output underline that it needs more time to create threads than to execute the sum 
```log
Using 33334 threads for 1000000 elements  
The total sum is: 499999500000  
Pthread create region time (ms): 539.010000  
Total time (ms): 669.730000  
Partial summing time over multiple cores (ms): 2.867000  
```
speedup: $\frac{0.65}{0.50}=1.3$
changing the number of threads is it possible to get a better speed up

---
excercise: ask to generate a version of pthread_grain in c++ using c++ threads