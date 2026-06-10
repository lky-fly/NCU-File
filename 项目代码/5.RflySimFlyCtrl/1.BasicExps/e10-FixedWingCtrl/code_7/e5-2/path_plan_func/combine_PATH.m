function [PATH_LIST_out] = combine_PATH(PATH_LIST,PATH_P)
%将PATH_P拼接到PATH_LIST中。
PATH_LIST_out=[];
     if(isempty(PATH_P))
         PATH_LIST_out=PATH_LIST;
     else if(isempty(PATH_LIST))
             PATH_LIST_out=PATH_P;
         else
             det_length=length(PATH_P(1,:))-length(PATH_LIST(1,:));
             if(det_length>0)
                 PATH_LIST=[PATH_LIST zeros(length(PATH_LIST(:,1)),det_length)-1];
                 PATH_LIST_out=[PATH_LIST;PATH_P];
             else if(det_length<0)
                     PATH_P=[PATH_P zeros(1,-det_length)-1];%无效向量表补充至列数相同
                     PATH_LIST_out=[PATH_LIST;PATH_P];
                 else
                     PATH_LIST_out=[PATH_LIST;PATH_P];
                 end
             end
         end
     end
end

