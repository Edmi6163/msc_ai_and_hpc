Let the instance spae b $X=\mathbb{R}^d$. A linear model computes an affine tranformation of the input features. 
- NOTE: sometimes we will call this a linear functoin, even though it is technically an affine function

# Learning Linear Models 
Many linear prediction models are obtained by composing an affine function with a _prediction function_ $\phi = \mathbb{R}\to y$. The resulting predicitor is $h_{w}(x)=\phi(w\top \tilde{x})$ where the choice of $\phi$ depends on the learning task (e.g regression, classification, etc etc).

### Regression
Is a supervised learning task that aims to learn a function $f: X \to \mathbb{R}$ that predicts a **continuous target value** form one or more input features using labeled training data.

# Linear regression
Linear regression learns a model that predicts real-valued outputs using a linear function in this augmented space. We assume that there is a linear relationship between X and Y.
The hypothesis class of linear regressino predictors is the set of linear functions


# Squared loss and Mean Squared Error
Squared loss is the most common function for linear regression. $$\ell(h(x),y)=(h(x)-y)^2$$ where $h(x)$ is the prediction and $y$ is the label 