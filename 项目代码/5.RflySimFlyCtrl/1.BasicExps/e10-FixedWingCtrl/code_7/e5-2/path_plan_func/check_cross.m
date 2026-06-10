function [cross_signal] = check_cross(x1i,y1i,x1f,y1f,x2i,y2i,x2f,y2f)
%判断线段A1(x1i,y1i)->A2(x1f,y1f)与线段B1(x2i,y2i)->B2(x2f,y2f)是否相交
%若相交，则cross_signal=1,否则为-1。
%A1A2=[x1f-x1i,y1f-y1i,0];
B1B2=[x2f-x2i,y2f-y2i,0];
B1A1=[x1i-x2i,y1i-y2i,0];
B1A2=[x1f-x2i,y1f-y2i,0];
% signal=dot(cross(B1B2,B1A1),cross(B1B2,B1A2));
signal=(B1B2(1)*B1A1(2)-B1B2(2)*B1A1(1))*(B1B2(1)*B1A2(2)-B1B2(2)*B1A2(1));%按上边表达式直接算
if(signal<=0)
    cross_signal=1;
else
    cross_signal=-1;
end
end

