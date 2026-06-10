function [PATH_LIST] = find_path(xic,yic,ri,xfc,yfc,rf,obs_in,tunnel_in,diri_in,dirf_in)
%得到所有符合要求的Dubins路径的切线段组合，存到PATH中。
%PATH每一行为[切线段向量表1 切线段向量表2 ... 无效向量表1 无效向量表2...],可以没有无效向量表
%
%切线段向量表为1行8列的向量，依次表示：
%[起点x坐标  起点y坐标 终点x坐标 终点y坐标 从起点到终点的方向角
% 上一段所连接的圆弧的转向(大于0为逆时针,否则为顺时针) 下一段所连接的圆弧的转向(大于0为逆时针,否则为顺时针)
% 线段长度]
%
%无效向量表为1行8列的向量，第8列为负数，其他列任意。

 PATH_LIST=[];
 
if(isempty(obs_in))
    circles=[xic yic ri;xfc,yfc,rf];%将需要【依次】经过的圆按顺序排列到circles中
    [PATH_T]=find_tangent_lines(circles,obs_in,tunnel_in);
    [PATH_C]=check_PATH(PATH_T,diri_in,dirf_in);
    [PATH_P]=pickout_PATH(PATH_C);
    [PATH_LIST]=combine_PATH(PATH_LIST,PATH_P);  
else
    for mid_cir_num=0:1:length(obs_in(:,1))
        %从obs_in中选出mid_node_num个圆作为中间圆构成中间圆列表,选择的排列放在cir_list_index中。
        cir_list_index_index=combnk(1:length(obs_in(:,1)),mid_cir_num);
        if(isempty(cir_list_index_index))
            circles=[xic yic ri;xfc,yfc,rf];
            [PATH_T]=find_tangent_lines(circles,obs_in,tunnel_in);
            [PATH_C]=check_PATH(PATH_T,diri_in,dirf_in);
            [PATH_P]=pickout_PATH(PATH_C);
            [PATH_LIST]=combine_PATH(PATH_LIST,PATH_P);        
        else
            for q=1:1:length(cir_list_index_index(:,1))
                 obs_list_index_p=perms(cir_list_index_index(q,:));
                 for r=1:1:length(obs_list_index_p(:,1))
                    obs_list_index=obs_list_index_p(r,:);
                    for arrange_index=1:length(obs_list_index(:,1))
                        %根据cir_list_index(arrange_index)的排列方法，选出cir_list
                        cir_list=[];
                        for k=1:1:mid_cir_num
                            cir_list(k,:)=obs_in(obs_list_index(arrange_index,k),:);            
                        end
                        circles=[xic yic ri;cir_list;xfc,yfc,rf];
                        [PATH_T]=find_tangent_lines(circles,obs_in,tunnel_in);
                        [PATH_C]=check_PATH(PATH_T,diri_in,dirf_in);
                        [PATH_P]=pickout_PATH(PATH_C);
                        [PATH_LIST]=combine_PATH(PATH_LIST,PATH_P);
                     end
                 end
            end
        end
    end
end

end
