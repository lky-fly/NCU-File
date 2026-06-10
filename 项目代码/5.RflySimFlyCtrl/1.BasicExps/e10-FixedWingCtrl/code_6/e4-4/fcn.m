function tn1= fcn(ch7,t)
%Function description:
%  Reset Integral when throttle < 1250
global tn
if ch7 < 1300
    tn = t;
    tn1=tn;
else
    tn1=tn;
end
