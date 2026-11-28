clc;
clear all;
A=importdata('mit.txt') ;
figure
subplot(211)
plot(A);
title('数据库数据')

%长度为5，阶数为5的S-G平滑滤波器
N=11;  
d=3;
M=(N-1)/2;

for m=-M:M
    for i=0:d
        S(m+M+1,i+1)=m^i;
    end
end
F=S'*S;
B=S*F^(-1)*S';



%------心电信号通过S-G平滑滤波器--------%
[L,L1]=size(A);
for i=1:M+1
    y(i,1)=B(:,i)'*A(1:N);
end

for n=M+2:L-M-1
    y(n,1)=B(:,M+1)'*A(n-M:n+M);
end

for i=0:M
    y(L-M+i,1)=B(:,M+1+i)'*A(L-N+1:L);
end
subplot(212)
plot(y);
title('S-G平滑滤波之后数据')

