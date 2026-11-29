## Spawning and joining thread
The master thread can spawm threads, and each thread can spawn threads as well. The number of spawned threads should be roughly the amount of cores -> pay attention to **oversubscription**. A thread can be joined or detached once, **note that joined or detached threads cannot be reused**.
All threads must be joined or detached within the scope of thei declaration. 
NOTE: the machine we are going to use for the project are very special (the one on the educ SLURM) are composed like this: 
A number of thread "called energy" (small core) with a slow clock designed to consume less power, than there are bigger core called "performance core" faster, and use hyperthread, where hyperthread is: 
In modern processor, the pipeline: Fetch->Decode->Execute->HB(could be heartbeat but need to check)
in hyperthread: Fetch->Decode-> Execute(the one above) behaving like a single core. 

- Scheme of how it's configured University system: Laptop ssh into SLURM (`ssh slurm.educ.di.unito.it`) that connect to n machines (remember: `sinfo` command to get info about system ), example with bash: `srun -p allnodes --pty bash`. All the machines are attached to the same networked file system (NFS, common protocol in UNIX). 

## Passing parameters to thread 


## Promises and futures 
C++ provides a mechanism for return-value-passing specifically designed to fit the characteristics of async execution: 
- The so called promises that are fullfilled in the future
- $s=(p,f)$ whre $p$ is a writable view of the state $s$ (the promise), f (the future), is a readable view of the state $s$ that can be accessed after being signaled by the promise.
We create the state s=(p,f) by initially declaring a promise $p$ for a specific data type T via `std::primise<T> p` and subsequentially assign the associated future $f$ with `std::future<T> f = p.get_future()`. 
- $p$ is passed as **rvalue reference** in the signature of the called function via `std::primise <T> &&p`. $p$ has to be moved using `std::move()` from the master thread to the spawned thread since `std::promise` is not copiable, otherwise it create a data race. 

## Creating task object
The "future" C++ header provides she `std::package_task` function that allow you to conveniently 

# Mutex variables


# Spawning and joining threads
We need to store the thread handles explicitly to be able to access them during the join phase. 






