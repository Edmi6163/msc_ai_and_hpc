Up to now we are dealing with threads/hyperthreading (fork-join model) [[09 Programming with Shared Memory]]. Communication cost grows with n thread. Stencil computation is an important computational design symchronization pattern *..is a mindset..*. 
The more a process doesn't do anything, the more inefficiency there is in the computation. 

# Data partitioning
Data parallelism is a programming model where the same operation (function) is applied in parallel to multiple independent partitions of a data set. The parallelism is exploited through a set of Workers **(map paradigm)** or instead their computations requires interactions among Workers,like messange exchanges or synchronizations (**stencil paradigm**), each computing the elements of the partition. 
Data parallel or Control parallel ? Well, it's an important choice old sport....

-> **Data partitioning** is the strategy of dividing input adn output data among available threads or processes, and directly influences the efficiency and performance of data parallel computations.

The difficult step is always write, as it must be an independent operation (crucial), especially in shared memory. 

## Example: Mandelbrot set
The Mandelbrot set is the set of all complex numbers $c \in C$ 
You always get 0, so it remains bounded. Nice visual, suggested checking online for good trip. It is an example used often in parallel programming as it embarassingly data parallel computation.


## Data distributes policies
How can we aggregate data into tasks and assign them to the available processing elements (Workers) so as to ensure balanced computation ?
In general, the assignment of tasks can be done *statically* or *dynamically*.

- Static task assignment (static means  before running): 
	- Input data is collection is partitioned once at the beginning, before the computation/kernel starts
	- Typpically, each partition has roughly the same size. 
	- Each Worker receives a fixed partition and processes it independently
- Dynamic static assignemnt (complicated per definition):
	- Input data collection is split into small partitions (**chuncks**)
	- Chunks are assigned to Workers on-demand using a dedicated scheduler, or they pull tasks from a central queue (**work sharing**) or steal work from other Workers (work stealing)
	- Small chunks produce better load balance but higher scheduling overhead and weaker locality.

Farm->farming (kubernetes is a farm). 

>The more jobs i have, the difficult it is to serve everything equally. 

Is it possible not to depend 

# Data distribution policies 
Static policies: 
- Standard policies: block,cyclic,block-cyclic
- No dynamic task scheduling overhead 

The size of the block called grain and is  variable

Dynamic policies: 
- Adapt task assignment to Workers to handle irregular workloads 
- Improved efficiency 
- Standard policies: on-demand, work-sharing and work-stealing
- Additional overhead due to tasks scheduling
- Improved efficiency for workloads with skewed computational demands 

Excercise: use block,cyclic to desing a c++ thread or pthread to create a mandelbrot thing.  (script,compute variance and a lot of fun thing, LLM).
Problem is workload distribution

## Matrix-vector multiplication example
The minimal task granularity is the computation of one $b_{i}$. We need $A_{i*}$ (i.e i-th row of A) and $x_{*}$ (i.e, all x)
Each $b_{i}$ con be computed independently
In real world scenarios, m and n are large numbers therefore to maximize single processor utilization, **each processor computes a partition of k tasks**

Possible questions: Is the minimal unit of parallelism ? and Can be further parallelize ? in matrix you can do: $reduced + map * [(x_{0}),(y_{0}),[(x_{1},y_{1})]]$.

For static data distribution is enough

- Block task distribution, the grain (block size chose), the block size is: 
 Cyclic task distribution: The task $t_{i}$ is assigned to $P_{i \% p|}$, given a block of size $c>0$ 

### Testing different static policies 
The block-cyclic distribution uses c=8 as the chunk size $E(20)=\frac{8.22}{20}=~41\%$ $$t=\frac{2*m*n}{8*(m*n+n+m)}$$  
### What about irregular data structures ? 
Some data structure are irregular. 
A Triangulated Irregular Network (TIN)


# Unbalanced workloads 
In the static data distribution, the data assignment is pretederminated at the program start: No extra overhead at runtime for assigning tasks to thread

### Arrays with non-uniform per-element cost


# Work-sharing and Work-stealing task scheduling
+ Work sharing: All workers threads share one concurrent task queue: 
	+ The queue is MPMC (multiple producer and multiple consumers) and can be implemented as lock-based or lock-free
	+ The threadPool is one possible implementation of the Work-Sharing pattern
	+ Simple and works well with few producers & medium/large tasks, may suffer contention on the queue. 
+ Work-Stealing: each Worker thread maintains a **local task queue**, tasks may be assigned to Workers using a round-robin or random policy or instead, start on Worker, idle Workers (i.e those with empty local queue) randomly steal (a batch of) tasks from other Workers queue. 
	+ Workers push/pop at the bottom (queue tail), thieves steal from the top (head)
	+ Improved locality and less contention
	+ Best for many tiny irregular tasks, less contention and occasional steal costs


### Example All-pairs distance Matrix
Consider $D$ as the MNIST dataset

## Computing the Mandelbrot set
For this irregular workload 

### Selecting the Partition/Task size
Choosing the task size (or partition size in static distributions) is critical for achieving good parallel performance
The right size balances workload distribution against overhead introduced by task scheduling and synchronization

Pipeline: suffer for the slower machine (waiting).

