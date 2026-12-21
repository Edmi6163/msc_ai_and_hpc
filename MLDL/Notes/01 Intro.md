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


We assume data is generated from an unknown probability distribution $D$  over $X \times Y$ 
the trianing set S is generated i.i.d from $D$

# Measuring prediction quality (loss)
To evaluate a hypothesis h, we need a way to measure how "wrong" a prediction is. This is done using a **loss function**: $$\ell: Y \times X \to \mathbb{R}_{\geq 0}$$
It assigns a penalty to predictiong $h(x)$ when the true label is $y$.

We measure the performance of a hypothesis using its **risk**, i.e, its expeted loss under the unknown distribution $D$
The risk of a hypothesis $h$ is defined as: $$R_{D}[h]=\mathbb{E}_{(x,y)\tilde D}[\ell(h(x),y)]$$
Where $R[h]$ is called the **expected risk** of h


Ideally, our goal is to learn the hypothesis that minimizes the expected risk
### The Population Risk Minimization
The population risk minimization principle states the best hypothesis $h^*$ is the one that minimizes thhe expected risk $$h^*=arg min R[h]$$
Where $R[h]$ is developed as above $R_{D}[h]$  for some hypothesis space H.


# Empirical Risk
Problem: Unfortunately $D$ is unknown and $R[h]$ cannot be directly computed :'(
SOLUTION: We approximate $R[h]$ using the training set S, i.e., sample drawn from $D$

Given a training set $S={(x_{1},y_{1},\dots,(x_{m},y_{m}))}$ ~ $D^m$, the emprikal risk of a hypothesis h is defined as: $$\hat{R}_{s}[h] = \frac{1}{m}\sum_{i=1}^{m} \ell(h(x_{i}),y_{i})$$
where $\hat{R}_{s}[h]}$ is called training error


# Empirical Risk Minimization
We can now define a learning principle that selects the hypothesis with the lowest empirical risk on the training set: 

>The **empirical risk minmization** principle states that the best hypothesis $\hat{h}^*$ is the one that minimizes the empirical risk: $$\hat{h}^* = arg min \hat{R}_{s}[h] =argmin \frac{1}{m}\sum_{i=1}^{m} \ell(h(x_{i}),y_{i})$$
where under $h \in H$ under both arg min

## ERM and Inductive bias
Recall [[01 Intro#Inductive Bias]]
For given class H, and a training sample S, the $ERM_{H}$ learner uses the ERM rule to choose a predictor $h\in H$, with the lowest possible error over S. Formally $$ERM_{\mathcal{H}} \in argmin \hat{R}_{s}[h]$$  


## ERM: design choices for a learning algorithm
$$
ERM_{\mathcal{H}}(S) \in \arg\min_{h \in \mathcal{H} \frac{1}{m}\ell(h(x_{i}),y_{i})}
$$
where: 
- The hypothesis space $\mathcal{H}$ ,i.e, the set of all possible functions that can be learning by the algorithm
- The loss function $\ell$ ,i.e, the function that measures how well a hypothesis performs on a given example 


# Evaluation
It is important to use *quantitative metrics* for evaluating a machine learning model. Typcal metrics for classification task (measuring the classifier performance): 
- Accuracy 
- Precision
- Recall 
- F1-Score

### Confusion matrix 
Binary classification {0,1}

| True Positive (TP)  | False Positive (TP) |
| ------------------- | ------------------- |
| False Negative (FN) | True Negative (TN)  |
- Precision: $\frac{TP}{TP+FP}$
- Recall: $\frac{TP}{TP+FN}$ => NOTE Recall focus on true label
- Accuracy: $\frac{TN+TP}{TP+FP+TN+FN}$
- F1: $2 \frac{Precision \times Recall}{Precision + Recall}$

While for multiclass classification metrics is it possible to use: 
- Micro-averaging: aggregate the contributions of all calsses:
	- $TP_{micro}= \sum_{i=1}^{C}TP_{i}$ ,same for TP,FN and TN, just change the metric in formula
- Macro-averaging: compute the metric independently for each class and then take the average. Treats alla classes equally. Thus is it more sensitive to the performance on the minority class. Given a metric M and C classes $$M_{macro}=\frac{1}{C}\sum_{i=1}^{C}M_{i}$$ where $M_{i}$ is the metric computed for class i versus all other class.

## Hold-out Validation
Get an estiamtion (or evaluation) on how the model generalize.
In the *holdout* method, the original data with labeled examples is partitioned into **two disjoint sets**: 
- Training set
- Test set
A classification model is then trained using the training set and its performance is evaluated on the test set.
Usually the test set is around 10% to 20% of the dataset

When splitting the dataset into training and test sets, it is important to ensure that both sets are representative of the overall dataset. 
> Stratified sampling ensures that the class proportions in both sets are similar to those in the original dataset which can lead to more reliable estimates of model performance

There are a few ways to split the dataset: Random Split without shuffle, Random split with shuffle and stratified split. 
Repeating the hold-out multiple times will produce different results, as the split is random, but NOTE that each split requires a new training of the model. We can repeat the hold-out validation multiple times and average the results. The average of $n$ independent repeatev validation each having mean $\mu$ and variance $\sigma^2$ is a new random validation having mean and variance: 
$$\frac{1}{n}=\sum_{i=1}^{n}E_{i}=\frac{1}{n}\sum_{i=1}^{n}\mu=\mu$$
$$\frac{1}{n^2}\sum_{i=1}^{n}\sigma^2=\frac{\sigma^2}{n}$$

# Cross Validation
If the dataset is large enough, the hold-out valiadation is a simple and effective method to estimate the error. However, if the dataset is small, to keep aside the substancial amount of data for testing may lead to a poor estimante of the generalization error. In this case we can use cross-validation.
In cross-validation, each sample is used for testing exactly once, while in repeated hold-out samples some samples may be used multiple tiems for testing and some may never be used for testing. 

# Leave-One-Out
Each sample is used for testing exactly once and all other samples are used for training. As a consequence, the generalization error is estimated with a very low bias but high variance. However, the computational const is very high, as we need to train the model $m$ times, where $m$ is the number of samples in the dataset. 