function [PATH_P] = pickout_PATH(PATH_C)
%从PATH_T中挑选出所有符合前后圆弧旋转方向匹配要求的路径,存入PATH_P中
%PATH_P每一行为一条可行路径。

PATH_P=[];
     if(~isempty(PATH_C))
         %统计各段各有多少条切线
         tangent_num=zeros(1,length(PATH_C(1,:))/8);
         for s=1:1:length(PATH_C(1,:))/8
             for t=1:4
                 if(PATH_C(t,8*s)>0)
                     tangent_num(1,s)=tangent_num(1,s)+1;
                 end
             end
         end
         
         tangent_nd=zeros(1,length(tangent_num))+1;
         %例：若PATH_C每行有2个切线段向量表，tangent_nd=[1 4]
         %则从PATH_C中依次选出第1行、第4行的切线段向量表组成一条完整路径。
         out_loop_break=-1;
         while(out_loop_break<0)
             PATH_P_temp=[];
             
             %按照tangent_nd选出一条路径
             for k=1:length(tangent_nd)
                 tangent_nd_num=1;
                 for p=1:4
                     if(PATH_C(p,8*k)>0)
                         if tangent_nd_num==tangent_nd(k)
                             PATH_P_temp=[PATH_P_temp PATH_C(p,8*k-7:8*k)];
                         break;
                         else
                         tangent_nd_num=tangent_nd_num+1;
                         end
                     end
                 end
             end
             PATH_P=[PATH_P;PATH_P_temp];
             
             %更新tangent_nd
             k=1;%最后一个数是最高位
             while(1)
                 if(tangent_nd(k)>=tangent_num(k))
                     if(k>=length(tangent_nd))
                         out_loop_break=1;
                         break;
                     else
                         k=k+1;
                     end
                 else 
                     tangent_nd(k)=tangent_nd(k)+1;
                     for h=1:1:k-1
                         tangent_nd(h)=1;
                     end
                     break;
                 end
             end
         end
         
         
         %对挑出来的检验是否符合前后圆弧旋转方向匹配要求
         PATH_P_ori=PATH_P;
         PATH_P=[];
         for k=1:length(PATH_P_ori(:,1))
             can_link=1;
             for n=0:length(PATH_P_ori(1,:))/8-2
                 if PATH_P_ori(k,8*n+7)~=PATH_P_ori(k,8*(n+1)+6)
                     can_link=-1;
                     break;
                 end
             end
             if(can_link>0)
                 path_P=PATH_P_ori(k,:);
                 PATH_P=[PATH_P;path_P];
             end
         end
         
     end
     
end





