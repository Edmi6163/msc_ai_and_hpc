%% MATLAB Laboratory 1 - Lecture 14 | Student template
% Complete the TODO expressions before running each section.
clear; clc;

%% A. Conditioning and accuracy (dense Hilbert matrices)
fprintf('\nTask A: n, cond2, relative residual, relative error\n');
for n = [6 10]
    H = hilb(n);
    xtrue = ones(n,1);
    b = H*xtrue;
    x = H\b; % TODO: solve H*x=b with backslash
    kappa = cond(H);  % TODO: cond(H)
    res = norm(b-H*x)/norm(b);    % TODO: relative residual
    err = norm(x-xtrue)/norm(xtrue);    % TODO: relative forward error
    fprintf('%d  %.3e  %.3e  %.3e\n',n,kappa,res,err);
end

%% B. Construct and solve a sparse tridiagonal system
n = 1000;
e = ones(n,1);
T = spdiags([-e 2*e -e],-1:1,n,n);
figure; spy(T); title('Sparsity pattern of T');
fprintf('\nTask B: n=%d, nnz=%d, predicted=%d\n',size(T,1),nnz(T),3*n-2);
assert(issparse(T) && nnz(T)==3*n-2);
xtrue = ones(n,1); b = T*xtrue;
x = T\b; % TODO: solve T*x=b with backslash
res = norm(b-T*x)/norm(b);    % TODO: relative residual
err = norm(x-xtrue)/norm(xtrue);    % TODO: relative forward error
fprintf('relative residual %.3e, relative error %.3e\n',res,err);

%% C. Direct solve, CG and diagonally preconditioned CG
n = 200; e = ones(n,1);
T = spdiags([-e 2*e -e],-1:1,n,n);
s = logspace(-2,2,n)';
S = spdiags(s,0,n,n);
A = S*T*S;
xtrue = ones(n,1); b = A*xtrue;
x0 = zeros(n,1); tol = 1e-8; maxit = 2000;
% Matrix construction is excluded from solver times. M setup is timed separately.
tic; M = spdiags(diag(A),0,n,n); tSetup = toc;
tic; xD = A\b; tD = toc;
% TODO: replace the placeholders with the two pcg calls from the handout.
tic; xCG = pcg(A,b,tol,maxit,[],[],x0); flagCG = NaN; rrCG = NaN; itCG = NaN; tCG = toc;
tic; xPC = NaN(n,1); flagPC = NaN; rrPC = NaN; itPC = NaN; tPC = toc;
X = [xD xCG xPC];
methods = {'Backslash','CG','PCG'};
flags = [NaN flagCG flagPC]; iterations = [NaN itCG itPC];
times = [tD tCG tPC];
fprintf('\nTask C: method, flag, iterations, relres, relerr, seconds\n');
for j = 1:3
    x = X(:,j);
    res = NaN; % TODO: recompute relative residual using A,b,x
    err = NaN; % TODO: relative forward error using xtrue,x
    fprintf('%-10s %g %g %.3e %.3e %.3e\n', ...
        methods{j},flags(j),iterations(j),res,err,times(j));
end
fprintf('PCG setup time: %.3e s\n',tSetup);
% NaN for direct method flag/iterations means not applicable.
fprintf('Reported relative residuals: CG %.3e, PCG %.3e\n',rrCG,rrPC);

%% Optional E. Jacobi: fixed iteration budget
% Complete the update and compare n=20 and n=80 after 300 steps.
for n = [20 80]
    e = ones(n,1); T = spdiags([-e 2*e -e],-1:1,n,n);
    xtrue = ones(n,1); b = T*xtrue; x = zeros(n,1); d = diag(T);
    for k = 1:300
        % TODO: x = ... (Jacobi residual correction)
    end
    fprintf('Jacobi n=%d: res=%.3e, err=%.3e\n',n, ...
        norm(b-T*x)/norm(b),norm(x-xtrue)/norm(xtrue));
end
