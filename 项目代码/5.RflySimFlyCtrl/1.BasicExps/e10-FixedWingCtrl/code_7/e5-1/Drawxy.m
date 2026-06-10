figure()
line_x = 0:0.1:1000;
line_y = line_x;
plot(line_x,line_y,'r--',x,y,'b')
legend('期望路径', '飞行路径')
% theta = 0:0.1:2*pi;
% Circlex=500*cos(theta);  
% Circley=500+500*sin(theta); 
% plot(Circlex,Circley,'r--',x,y,'b')
% legend('期望路径', '飞行路径')
xlabel('x(m)')
ylabel('y(m)')
axis([0 1000 -10 1000]); 