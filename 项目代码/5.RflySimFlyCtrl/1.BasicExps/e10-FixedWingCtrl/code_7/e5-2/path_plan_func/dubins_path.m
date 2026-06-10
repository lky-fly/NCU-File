function [SL,SD,SX,SY]=dubins_path(xi,yi,alpha,ri,xf,yf,beta,rf,diri,dirf,obs_in,tunnel_in)
%出发位置(xi,yi)，出发方向alpha，出发时转弯半径ri,出发时转弯方向diri(diri>0则逆时针，否则为顺时针)
%终止位置(xf,yf)，终止方向beta，终止时转弯半径rf，终止时转弯方向dirf(dirf>0则逆时针，否则为顺时针)。
%obs_in为障碍物列表，每行为[ 障碍物x坐标 障碍物y坐标 障碍物半径];
%tunnel_in为隧道，tunnel_in为1行3列的矩阵，第一行为[ 隧道x坐标 隧道y坐标 隧道方向(范围0到2pi) 隧道长度]


%SL：最短轨迹对应的各段路径向量表，每行为一段切线或圆弧。
%若首列为进入圆弧的切线方向(0~2*pi)，则后6列分别为 圆弧上起始坐标x 圆弧上起始坐标y 圆弧上终止坐标x 圆弧上终止坐标y  圆弧半径  圆弧方向(大于0为逆时针，否则为顺时针)
%首列为-1，后6列分别为 切线起始坐标x 切线起始坐标y 切线终止坐标x 切线终止坐标y 0 0
%SD为最短路径长度，最短路径的坐标点为(SX,SY)
SL=[];SD=-1;SX=[];SY=[];

alpha=mod(alpha,2*pi);
beta=mod(beta,2*pi);

%计算出发、终止时转弯圆弧的圆心
xic=xi-sign(diri)*ri*sin(alpha);
yic=yi+sign(diri)*ri*cos(alpha);
xfc=xf-sign(dirf)*rf*sin(beta);
yfc=yf+sign(dirf)*rf*cos(beta);


[PATH_LIST]=find_path(xic,yic,ri,xfc,yfc,rf,obs_in,tunnel_in,diri,dirf);

%隧道路径点坐标
Xtu=[];Ytu=[];
if(~isempty(tunnel_in))
[Xtu,Ytu]=myline(tunnel_in(1),tunnel_in(2),tunnel_in(3),tunnel_in(4));
end

%将PATH_LIST内每一行的切线向量表补充圆弧，得到一条完整的有效路径。
if(~isempty(PATH_LIST))
    for k=1:1:length(PATH_LIST(:,1))
        PATH_length=0;
        X=[];Y=[];L=[];
        mid_break=-1;%若PATH_LIST某一行后一部分为若干无效向量表，则在读取到无效向量表时停止补充圆弧并提前退出
        for n=0:1:length(PATH_LIST(1,:))/8-1
            if(PATH_LIST(k,8*n+8)<0)%读取到无效向量表
                %最后一段圆弧
                dtheta=Roll_arc(PATH_LIST(k,8*(n-1)+5),beta,dirf);
                [X_last,Y_last]=arc(PATH_LIST(k,8*(n-1)+3),PATH_LIST(k,8*(n-1)+4),PATH_LIST(k,8*(n-1)+5),dtheta,rf,dirf);
                X=[X X_last];
                Y=[Y Y_last];
                L=[L;mod(PATH_LIST(k,8*(n-1)+5),2*pi) X_last(1) Y_last(1) X_last(length(X_last)) Y_last(length(Y_last))  rf dirf];
                PATH_length=PATH_length+dtheta*rf;
                mid_break=1;
                break;%本条路径结束
            else 
                %先圆弧，再直线
                if(n<1)
                    dtheta=Roll_arc(alpha,PATH_LIST(k,5),diri);
                else
                    dtheta=Roll_arc(PATH_LIST(k,8*(n-1)+5),PATH_LIST(k,8*n+5),PATH_LIST(k,8*n+6));
                end
                if(dtheta==0)
                    X1=[];Y1=[];
                else
                    if(n<1)
                        r_this=ri;
                        [X1,Y1]=arc(xi,yi,alpha,dtheta,ri,diri);
                        L=[L;mod(alpha,2*pi) X1(1) Y1(1) X1(length(X1(1,:))) Y1(length(Y1(1,:)))  ri diri];
                    else
                        r_this=calculate_r(PATH_LIST(k,8*(n-1)+3),PATH_LIST(k,8*(n-1)+4),PATH_LIST(k,8*(n-1)+5),PATH_LIST(k,8*n+1),PATH_LIST(k,8*n+2),PATH_LIST(k,8*n+5));
                        [X1,Y1]=arc(PATH_LIST(k,8*(n-1)+3),PATH_LIST(k,8*(n-1)+4),PATH_LIST(k,8*(n-1)+5),dtheta,r_this,PATH_LIST(k,8*(n-1)+7));
                        L=[L;mod(PATH_LIST(k,8*(n-1)+5),2*pi) X1(1) Y1(1) X1(length(X1(1,:))) Y1(length(Y1(1,:)))  r_this PATH_LIST(k,8*(n-1)+7)];
                    end
                    PATH_length=PATH_length+r_this*dtheta;
                end
                [X2,Y2]=myline(PATH_LIST(k,8*n+1),PATH_LIST(k,8*n+2),PATH_LIST(k,8*n+5),PATH_LIST(k,8*n+8));
                L=[L;-1 X2(1) Y2(1) X2(length(X2)) Y2(length(Y2))  0 0];
                X=[X X1 X2];
                Y=[Y Y1 Y2];
                PATH_length=PATH_length+PATH_LIST(k,8*n+8);                
            end
        end
        if(mid_break<0)
            %最后一段圆弧
                dtheta=Roll_arc(PATH_LIST(k,length(PATH_LIST(1,:))-3),beta,dirf);
                [X_last,Y_last]=arc(PATH_LIST(k,length(PATH_LIST(1,:))-5),PATH_LIST(k,length(PATH_LIST(1,:))-4),PATH_LIST(k,length(PATH_LIST(1,:))-3),dtheta,rf,dirf);
                L=[L;mod(PATH_LIST(k,length(PATH_LIST(1,:))-3),2*pi) X_last(1) Y_last(1) X_last(length(X_last)) Y_last(length(Y_last))  rf dirf];
                X=[X X_last];
                Y=[Y Y_last];
                PATH_length=PATH_length+dtheta*rf;
        end
        if(SD<0)
            SD=PATH_length;
            SL=L;
            SX=X;
            SY=Y;
        else
            if SD>PATH_length
               SD=PATH_length;
               SL=L;
               SX=X;
               SY=Y;
            end
        end
    end
end
end



