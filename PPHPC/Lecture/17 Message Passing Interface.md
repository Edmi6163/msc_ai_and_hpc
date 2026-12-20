# Message Passing Model
(logical view)
p proceses, each with its private address space. Data placement, partitioning, and movement are explicit responibilities of the programme.
Most point-to-point interactions are two sided: 
- one process that has the data sends (MPI_send)
- one process that needs the data receives (MPI_Recv)


- Strenghts: 
	- Relative simple performance
	- Offers high performance by co-locating data with computation
	- General model (portability) that can be used in all systems
Challenges -> explicit coordination can increase programming complexity

Send without having a receive may block the program

# User-level Message-Passing Programming
Two primary mechanism are needed:
#todo missing something
Single Program Multiple Data
Multiple Program Multiple Data
### MPMD model:
Sperate program for each executable. Different executables participae in the same parallel application. Processes cooperate through an explicit communication library, e.g MPI.

### SPMD model:
The same executable is launched in multiple processes:
- Different logical flows merged into one program
- Control statements select different parts for each process to execute 
NOTE: SPMD is the most common MPI execution model


## Message Passing in MPI
MPI is a standard interface for message-passing programs. MPI is a library. MPI provides a series of tools for communication. 

No implicit shared address space (MPI-3 introduced shared-memory windows for processes mapped on the same mode).

Communication and Synchronization operations are MPI library calls:
- Communication: 
	- Point-to-point communication
	- Collective communication
- Synch:
	- Explicit synchronization, i.e. MPI_Barrier
	- Implicit synchronization induced by communication
		- Matching send/receive
		- Collective operations require all processes in the communicator to call them
	- Other functions for querying the MPI library runtime: 
		- MPI_Comm_size
		- MPI_Comm_rank
		- MPI_test/MPI_Wait

## Scope of the MPI standard
MPI is a large standard other than: 
- process startup and finalization 
- communication and ranks 
- point-to-point communication
- blocking 

### Core MPI functions
Simple to get started, Simple programs use only six library routines
- MPI_init: initializes MPI
- MPI_Finalize: terminates MPI
- MPI_comm_size: determines the number of process in a communicator
- MPI_Comm_rank: determines the rank of the calling process in the communicator

## SPMD model in MPI
The same program is executed by all P processes (SPMD model). Each process chooses a different execution path depending on its rank
The rank is unique within a communicator and range from 0 to P-1


### Starting and Terminating MPI programs 
- `int MPI_Init(int* argc,char **argv)`:
	- No MPI calls before this call
	- Parse the command line, striping off MPI arguments
	- Initialize the MPI environmnent
- `int MPI_Finalize()`:
	- No MPI calls after this call
	- Performs clean up terminate the MPI environmnet
- Return codes:
	- MPI_success on success

## Communicator
MPI_Comm: 
Defines the scope of communication, communication domain
A communicator consists of: 
- a group of processes
- a communication context
The processes in the group are allowed to communicate between each other
Ranks are local to a communicator

Communication inquiry functions: 
`int MPI_Comm_size(MPI_Comm comm,int* size)`: stores in size the number of processes in the communicator comm
`int MPI_Comm_rank(MPI_Comm comm,int* rank)`: Stores in rank the rank of the calling process in the communicator comm

### MPI on the spmcluster

In the spmcluster the MPI implementation installed is Open MPI v5.0.3

SLURM and MPI: `srun --mpi=pmix`


# Sending and Receiving Messages
source and dest are the ranks of the porcesses in the communicator comm.
count is the number of elements of MPI datatype dt, not the number of bytes. 
Instead of specifying an exact source and tag, the receiver may use wildcards, Wildcards can be used only on the receiver side. 
If wildcards are used, the actual source and tag can be inspected through the MPI_status.

# Receiver status
The MPI_status status, is an output object filled by receive and completion operations, it contains the source,tag and error of the communication
The message tag is an integer value $0 \leq tag \leq$`MPI_TAG_UB`
A receive matches a message by communicator,source and tag.


---
### exercise in class 
We have a number of client, implement protocol: any client throw a random number and send it to server and the server answer with a function (like sqrt of the number sended), define a termination protocol, so how to identify the last message ? #todo asked in exam!!

----


MPI_init start a TCP connection between process, $n^2$ communication channels.
To compile `mpicc` or `mpicxx` and `mpirun` (installed from apt)
To run: 
- local: `mpirun -np nrunningtimes ./exec` 
- ssh: ``


## MPI Tags
A tag is an integer label attached to a message
Tags are used to distinguish different logical message kinds.


# Communication taxonomy
Communication patterns:
- Point-to-point communication
- Collective communication
Synchronization with the communication peer: 
- Synchronous communication: rendevouz semantics
- Asynchronus communicaiton: the sender may complete wihtout waiting for the receiver to star the matching receive


## Synchronous send: rendezvous semantics


## Asynchronous send: buffered behavior
This usually requires buffering, e.g, copying data into an MPI internal buffer
There is no rendezvous synchronization 


## MPI definitions of Blocking and Non-Blocking
**Blocking**: A blocking call returns after the local part of operation is completed
 - For a blocking send, the send buffer can be safely reused when the call returns
 - This does not imply that the matching receive has completed 
 - With limit buffer capacity, a blocking send may behave as a synchronise send 

**Non-blocking**: A non-blocking call returns immediatly after the operation is started
- The operation remains pending and may progress while the program continues
- The user 

### Blocking communication and deadlock
The `MPI_Send` may block until the matching receive is posted or enough buffering is available If it blocks -> deadlock :(
Another case: sending data to the right-hand side neighbr on a ring (same problem as dijkstra dining philosopher problem)
Recall => deadlock can be solved by breaking the circular stuff 

## Why can MPI_send block ? 
MPI_send returns when it is safe to refuse the application buffer


## Non blocking send/receive
Processing continues immediately without blocking 


## MPI non overtaking propoerty: matching order
If a single threaded sender sends two message using the same destination, tag and communicator, and the receiver posts MPI_Irecv with the same source, communicator



## How to use OpenMP
instend of having MPI_Send(x) and MPI_send(y) where x and y are two float, to reduce latency  send an array of 2 float instead of having 2 different send. If the type are different (float,int) send a struct: 
- definine a new `MPI_datatype`, and explicit is contiguous: `MPI_Type_contiguous()`, then commit the data type (only after committing you can use it): `MPI_type_commit()` 
- 