function [PATH_T] = find_tangent_lines(circles,obs_in,tunnel_in)
%PATH_T行数为4，第8n+1到第8n+8列为circles内第n+1个圆到第n+2个圆不穿过obs_in和tunnel_in的所有切线的切线段向量表
% figure
% plot_circle(circles(1,1),circles(1,2),circles(1,3));
% hold on
% plot_circle(circles(2,1),circles(2,2),circles(2,3));
% for k=1:length(obs_in(:,1))
%     plot_circle(obs_in(k,1),obs_in(k,2),obs_in(k,3));
% end 

PATH_T=[];

if(~isempty(tunnel_in))
    [XTU,YTU]=myline(tunnel_in(1),tunnel_in(2),tunnel_in(3),tunnel_in(4));%隧道路径%只有一条隧道
end

for cir_y=1:length(circles(:,1))-1
    %找第cir_y个圆cir_y+1个圆的所有不穿过obs_in和tunnel_in的切线
    PATH_t=[];%行数为4，每行为1个切线段向量表或无效向量表（向量表定义见find_path函数）
    %得到两个圆之间的4条切线段
    [PATH_t]=tangent_lines(circles(cir_y,1),circles(cir_y,2),circles(cir_y,3),circles(cir_y+1,1),circles(cir_y+1,2),circles(cir_y+1,3));
    %检测各切线是否穿过obs_in和tunnel_in，如果是则将PATH_t中对应的切线向量表换为无效向量表。
     for k=1:4
         
         is_cross_obs=-1;%obs_in和tunnel_in都看做障碍
         [Xt,Yt]=myline(PATH_t(k,1),PATH_t(k,2),PATH_t(k,5),PATH_t(k,8));%要检测的切线
         if(~isempty(obs_in))
             %检测是否穿过隧道tunnel_in
             if(~isempty(tunnel_in))
                 is_cross_tunnel=check_cross(XTU(1),YTU(1),XTU(length(XTU)),YTU(length(YTU)),Xt(1),Yt(1),Xt(length(Xt)),Yt(length(Yt)));
                 if is_cross_tunnel>0
                     is_cross_obs=1;
                     PATH_t(k,:)=[0 0 0 0 0 0 0 -1];%path中对应的切线向量表换为无效向量表。
                 end
             end
             if(is_cross_obs<0)
                 %检测是否穿过obs_in
                 for n=1:length(obs_in(:,1))
                     distance=min(sqrt((Xt-obs_in(n,1)).^2+(Yt-obs_in(n,2)).^2));
                     if(distance-obs_in(n,3)<-0.01)%应为distance-obs_in(n,3)<0，但为了保证精确度，设为了distance-obs_in(n,3)<-0.01
                         is_cross_obs=1;
                         PATH_t(k,:)=[0 0 0 0 0 0 0 -1];
                         break;
                     end
                 end
             end
         end
%          if(is_cross_obs>0)
%              plot(Xt,Yt);
%          else
%              plot(Xt,Yt);
%          end
%          hold on
     end
    if(PATH_t(1,8)+PATH_t(2,8)+PATH_t(3,8)+PATH_t(4,8)==-4)
        PATH_T=[];%按circles内圆的顺序无路径，结束整个函数
        break;
    else
        PATH_T=[PATH_T PATH_t];%将circles内第cir_y个圆到第cir_y+1个圆的路径添加到从起始圆到终止圆的路径中
    end
end
end
