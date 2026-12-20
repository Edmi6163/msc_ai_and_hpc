# Typi al HPC workflow
- First step: A physical description of the problem 
- Second step: Since no analyitical or experimental solutions are available, a mathematical discretisation of the problem is provided 
- Thirds step: A implementation of the mathematical discretisation of the problem physical problem is solved on a Supercomputer as fastest as possible
- Fourth step: numerical results are validated 

Supercomputer -> Multiple heterogeneous resources connecting together by high performance network 

Given a problem, there could be two different ways to exploit resourceson Supercomputers:
- Amdhal's law: We can increase the number of resources to solve the problem faster 
- Gustafson's law: We can increase the number of resource to solve a bigger problem 

In both cases we need to define what does it mean measuring performance of HPC applications
The goal is to understand how efficiently the application exploit the available resources


There could be different metrics to capture the performance of HPC applications. 
# Time-to-solution metric
Time-to-solution: the time given to make ...


To understand how good are performance of our application we have to compare the achieved performance with a reference value
We can find it by dividing ideal time and achieved time. 

The instruction set architecture is composed by different types of instrictions (arithmetic,load/store,logic,conditional,...)
However, typical HPC applications require mostly Floating Points Operation (FLOPs).

# FLOPs-to-solution metric 
$\frac{FLOPS_{achieved}}{FLOPs_{peak}}$. 

FLOPs-to-solution is a good metric to understand application efficiency, however it is able to capture only the floating point operations processed by the application. It does not . It does not capture other applications characteristics
Applications can be subdivided into three categories: 
- Compute-bound 
- Memory-bound
- I/O-bound
# Roofline model
(from an article: could be a good read)
There are different variant of the roofline model, but the simplest case, we can say that the roofline model relates tow quantities (memory and processor)
- The floating point operations processed by the application
- The byte transferred by the memory
The arithmetic intensity of an **application** as : $AI = \frac{FLOPS}{BYTES}$
so: 
1. Estimate the arithmetic intensity of an application
2. We execute the application measuring the time-to-solution
3. We compute the application efficiency: $$\eta = \frac{\frac{FLOPs}{T}}{min(PeakFLOPS,PeakBW * AI)}$$ $$PeakFLOPs = cores \times \frac{cycle}{second} \times \frac{FLOPs}{cycle}$$
$$PeakBW = \frac{Transfer}{s} \times Nchannels \times \frac{BusWidth_{bit}}{8}$$
Useful linux command -> lscpu,dmidecode


This model give us the possibility to categorize most of the hpc applications. Basing on the arithmetic intensity we are able to categorize typical HPC workloads (usually memory bound). This allows us to detect performance bottlenecks and optimisation benefits

## Matrix-multiplication
There are a lot of algorithms to do matrix matrix multiplication.
!!graphs of real example in slide 24!!

# Example broadwell
`roofline.cpp`: Three kernels with a tunable balance between 
Recall -> limpack benchmark [[01  Introduction]]

suggestion if run on HPC4AI use broadwell partition and use performance calculation in the slide. 