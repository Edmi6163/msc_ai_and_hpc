Definition of Machine Learning: A computer program is said to learn from experience E with respect to some class of tasks T and performance measure P, if its performance at tasks in T, as measured by P, improves with experience E.

So you have: 
- a task -> predict something
- performance measure -> how accurate your prediction is
- experience -> the past watermelons you bought
This is a typical example of supervised learning.

The process of using machine learning algorithms to build models from data is called **training**. Data used in the training phase are called **training data**, the set of all training examample is called **training set**.
>The objective of machine learning is to find a hypothesis able to match or approximate ground-truth on unseen data.

Tasks can be: 
- Predictive: 
	- Classification -> binary or multiclass
	- Regression
	- ...
- Descriptive:
	- Clustering
	- Association rules 
	- ...
Supervised Learning: the label is provided by the user, e.g., classification, regression
Unsupervised learning: the label is not provided,e.g, clustering, dimensionality reduction
Predictive tasks: are usually supervised, while descriptive tasks are usually unsupervised 

> The goal of machine learning is to learn a model that can generalize well to unseen data

In most cases data is assumed to be **i.i.d**: **Independent and Identically distributed**

- The hypothesis space is the set of all possible hypotheses that can be learned by the learning algorithm. 
- A hypothesis is consistent with the training data if it correctly classifies all training examples. 
- The version space is the set of all hypotheses that are consistent with the training data.
# Inductive Bias
Inductive bias is the set of assumptions that allows a learning algorithm to generalize beyond observed data. It arises both from: 
- the choice of hypothesis space (representational bias)
- the strategy/criterion of the learning algorithm for selecting hypotheses (preference bias)
> Every learning algorithm requires an inductive bias.

Among comptigin hypotheses equally consistent with the data, the simplest one should be selected (Occam's razor)

# No Free Launch Theorem
> No learning algorithm is universally better than any other when their performance is averaged across all possible problems

-> proof in the slide 43-46
We proved that: $$\sum_{f}E_{ote}(A|X,f)=\frac{1}{2}2^{|X|} \sum_{x \in X\X} P(x)$$
This result it shows that the average out-of-sample error of a learning algorithm is independent of the alearning algorithm itself, which means that no learning algorithm is better than any other when averaged over all possible problems 
>Note that if we fix an example x and a hypothesis h, half of these function will disagree with h on x, while the other half will agree

The choice of learning algorithm should be guided by the specific characteristics of the problem at hand

# Empirical Risk Minimization

The **Learner** is a function A that maps a training set S to a hypothesis h: 
- Learner's input: 
	- Domain set X: set of all possible inputs (images,text, etc)
	- Label set Y: set of all possible outpus (classes,real values,etc)
	- Training set $S = {(x_{1},y_{1}),...,(x_{m},y_{m})}$: a finite set of examples drawn from $X*Y$
- Learner's output: 
	- A prediction rule h: $X\to Y$ called a hypothesis or predictor