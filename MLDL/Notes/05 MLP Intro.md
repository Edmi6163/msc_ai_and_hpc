# The Perceptron
A perceptron takes as input several inputs and it produces a single binary output. The step function is used to produce the binary output of the perceptron: $$\hat{y} = H(w * x + b)$$
Where: 
- $H$ is the Heaviside step function
- w are the weights
- x is the feature vector 
- b is the bias 

Y labels $\in {-1,1}$

The perceptron is a linear classifier with a prediction function. 

## The perceptron convergence theorem
**Assumption 1**: Linear Separability: The data is linearly separable with margin $\gamma$ 
**Assumption 2**: Bounded Coorrdinates: $R \in R$, Every points it's bounded in R limit from the center of the feature space.

>Theorem: Perceptron Convergence -> The Perceptron Learning Algorithm makes at most $\frac{R^2}{\gamma^2}$ updates

# A network of perceptrons 
The output of the prior layer is the input of the next one


## A perceptron based neural network 
Perceptron can express only very simple linear concepts.

# From Perceptrons to Sigmoid neurons
The perceptron are not differentiable (due to step activation function) which makes it difficult to optimize them. Small changes in any weight should cause a small changes in the output.

# Sigmoid neurons
A sigmoid neuron is defined as a neuron where the output is computed using the formula: $$\sigma = \frac{1}{1+e^{-z}}$$ 
# Neural Networks are Universal Approximators
**UNIVERSAL APPROXIMATION THEOREM**
Let $I^n = [0,1]^n$ where $I$ is the input. 


# Architecture of a Feedforward Neural Network
A feedforward neural network is organized in layers of neurons: 
- the input layer that represents the inputs (define the input)
- one or more hidden layers that transform the inputs into useful internal representation
- the output layer that produces the final output

Multilayer perceptrons despite not being built out of percpetrons

## Input layer
Is not a proper layer, it only reperesents the inputs to the network, its number of neurons is equal to the dimensionality of the input vectors, e.g in MNIST the input data are 28x28 pixel each image has 784 pixel

## Hidden layers
The hidden layers are between input and output layer. They are called "hidden" because they are not directly observable from the input or output of the network. The number of hidden layers and the number of neurons in each hidden layer are **hyperparameters** that need to be choosen when designing the network.



# Output layer
The output layer is the final layer of the network, and it produces the output of the network, its number of neurons depends on the specific task the network is designed to perform.

# Parameters of a Neural Network
The parameters are the weights and bias of the network,i.e $\theta={W^{l},b^{l}}^L$   
So, given a neural network architecture with *L* layers, with each layer $l$ having $m_{l}$ neurons the parameters of the network are: $W^L \in \mathbb{R}^{m_{l} * m^{l-1}}$
Thus the number of parameters in the network is: $$\sum_{l=1}^{L}(m_{l}*m_{l-1}+m_{l})=\sum_{l=1}^{L} m_{l}(m_{l-1}+1) $$

# Learning in neural networks 
Neural Networks are typically trained via an **optimization process** that aims to find the parameters (weights and biases) that minimize a certain objective function $min_{\theta}l(f_{\theta};X,y)$, where $l$ is a loss function of the weights and biases of the network, and it measures how the network performs (well or poorly) on the training data (X,y). Hence we are minizing an emprical risk [[01 Intro]].

The hypothesis space of a neural network is very large, and it is not possible to give a simple characterization of it (it depends on the architecture, the activation function, and the parameters of the network).